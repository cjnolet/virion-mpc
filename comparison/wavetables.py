#!/usr/bin/env python3
"""Analyze the user-supplied Adam Szabo archive and prepare personal local resources.

Samples and derived resources must stay local: the archive's notice prohibits
bundling or re-uploading them. No watermark removal, normalization or phase
alignment is performed. Original IEEE float samples are preserved.
"""
import argparse
from collections import Counter
import hashlib
import json
from pathlib import Path
import re
import struct
from zipfile import ZipFile

import numpy as np


def float_wave(raw):
    if len(raw)<12 or raw[:4]!=b'RIFF' or raw[8:12]!=b'WAVE' or struct.unpack_from('<I',raw,4)[0]+8-len(raw) not in (0,4):
        raise ValueError('Invalid RIFF/WAVE container')
    chunks={};position=12
    while position<len(raw):
        if position+8>len(raw):raise ValueError('Truncated WAV chunk')
        tag=raw[position:position+4];size=struct.unpack_from('<I',raw,position+4)[0]
        end=position+8+size
        if end>len(raw):raise ValueError('Truncated WAV payload')
        if tag in chunks:raise ValueError('Duplicate WAV chunk')
        chunks[tag]=raw[position+8:end];position=end+(size&1)
    if position!=len(raw):raise ValueError('Missing WAV chunk padding')
    if b'fmt ' not in chunks or b'data' not in chunks or len(chunks[b'fmt '])<16:
        raise ValueError('Missing WAV format/data')
    kind,channels,rate,byte_rate,align,bits=struct.unpack_from('<HHIIHH',chunks[b'fmt '])
    if (kind,channels,bits,align)!=(3,1,32,4) or not rate or byte_rate!=rate*4:
        raise ValueError('Expected mono IEEE float32 WAV')
    match=re.match(rb'<!>(\d+) ',chunks.get(b'clm ',b''))
    if not match:raise ValueError('Missing explicit wavetable frame metadata')
    frame_size=int(match.group(1))
    if frame_size<64 or frame_size>4096 or frame_size&(frame_size-1):raise ValueError('Unsupported frame size')
    samples=np.frombuffer(chunks[b'data'],dtype='<f4')
    if not samples.size or samples.size//frame_size>128 or samples.size%frame_size or not np.isfinite(samples).all() or np.max(np.abs(samples))>4:
        raise ValueError('Invalid wavetable samples/frame boundaries')
    return rate,samples.reshape(-1,frame_size)


def describe(frames):
    audio=frames.astype(np.float64);size=audio.shape[1]
    rms=np.sqrt(np.mean(audio**2,axis=1));spectra=np.abs(np.fft.rfft(audio,axis=1))**2
    cumulative=np.cumsum(spectra[:,1:],axis=1);total=cumulative[:,-1]
    limits=np.argmax(cumulative>=total[:,None]*.99,axis=1)+1
    anti=np.sqrt(np.mean((audio[:,:size//2]+audio[:,size//2:])**2,axis=1))/np.maximum(rms,1e-12)
    result={'frames':len(frames),'samples_per_frame':size,'peak':float(np.max(np.abs(audio))),
        'max_absolute_dc':float(np.max(np.abs(np.mean(audio,axis=1)))),
        'median_harmonic_99pct_energy':float(np.median(limits)),
        'median_half_cycle_antisymmetry_error':float(np.median(anti)),
        'sample_sha256':hashlib.sha256(frames.tobytes()).hexdigest()}
    if len(audio)>1:
        dot=np.sum(audio[:-1]*audio[1:],axis=1)
        denom=np.linalg.norm(audio[:-1],axis=1)*np.linalg.norm(audio[1:],axis=1)
        result['adjacent_frame_correlation_min']=float(np.min(dot/np.maximum(denom,1e-12)))
        result['adjacent_frame_correlation_median']=float(np.median(dot/np.maximum(denom,1e-12)))
    if len(audio)>2:
        # Diagnostic only: fit each interior frame to a convex blend of its
        # neighbors at their original captured phases. Never alter the samples.
        delta=audio[2:]-audio[:-2]
        norm=np.sum(delta*delta,axis=1)
        weights=np.clip(np.sum((audio[1:-1]-audio[:-2])*delta,axis=1)/np.maximum(norm,1e-24),0,1)
        residual=audio[1:-1]-(audio[:-2]+weights[:,None]*delta)
        errors=np.sqrt(np.mean(residual**2,axis=1))/np.maximum(rms[1:-1],1e-12)
        result['neighbor_convex_blend_residual_median']=float(np.median(errors))
        result['neighbor_convex_blend_residual_max']=float(np.max(errors))
    return result


def write_resource(path,magic,tables,size):
    with path.open('wb') as output:
        output.write(magic);output.write(struct.pack('<III',1,size,len(tables)))
        for identity in range(len(tables)):
            frames=tables[identity]
            output.write(struct.pack('<HH',identity,len(frames)))
            output.write(frames.astype('<f4',copy=False).tobytes())


def prepare(archive,output):
    tables={};classic={};records=[];sizes=set()
    with ZipFile(archive) as source:
        if sum(item.file_size for item in source.infolist())>128*1024*1024:raise ValueError('Archive exceeds uncompressed sample budget')
        for item in source.infolist():
            if not item.filename.endswith('.wav'):continue
            if item.file_size>16*1024*1024:raise ValueError('Oversized wavetable WAV')
            kind='ti' if item.filename.startswith('Virus TI Wavetables/') else 'classic' if item.filename.startswith('Virus Classic Waveforms/') else None
            if not kind:continue
            filename=Path(item.filename).name
            match=re.match(r'(\d+) (.+)\.wav$',filename) if kind=='ti' else re.match(r'Wave (\d+)\.wav$',filename)
            if not match:raise ValueError(f'Unrecognized wavetable filename: {filename}')
            identity=int(match.group(1))-(1 if kind=='classic' else 0)
            raw=source.read(item);rate,frames=float_wave(raw);sizes.add(frames.shape[1])
            target=tables if kind=='ti' else classic
            if identity in target:raise ValueError('Duplicate waveform identity')
            target[identity]=frames
            records.append({'kind':kind,'id':identity,'filename':item.filename,'rate_metadata':rate,
                            'source_sha256':hashlib.sha256(raw).hexdigest(),
                            'riff_declared_size_delta':struct.unpack_from('<I',raw,4)[0]+8-len(raw),**describe(frames)})
        notice=source.read('Read Me.txt').decode('utf-8-sig').replace('\r\n','\n')
    if set(tables)!=set(range(1,100)) or set(classic)!=set(range(2,64)) or len(sizes)!=1:
        raise ValueError('Expected TI tables 1..99 and classic waves 2..63 at one frame size')
    size=sizes.pop();phase=np.arange(size,dtype=np.float64)/size
    sine=np.sin(2*np.pi*phase).astype('<f4').reshape(1,-1)
    triangle=(4*np.abs((phase+.75)%1-.5)-1).astype('<f4').reshape(1,-1)
    tables[0]=sine;classic[0]=sine;classic[1]=triangle
    output.mkdir(parents=True,exist_ok=True)
    write_resource(output/'ti-wavetables.vwt',b'VirionWT',tables,size)
    write_resource(output/'classic-waveforms.vcw',b'VirionCW',classic,size)
    (output/'source-notice.txt').write_text(notice)
    manifest={'format':1,'source_archive':archive.name,'archive_sha256':hashlib.sha256(archive.read_bytes()).hexdigest(),
        'usage':'personal_local_analysis_only_not_for_bundling_or_upload',
        'sample_processing':'original float samples preserved; no normalization, DC removal, phase alignment or watermark removal',
        'generated_missing_entries':['TI table 0: analytic sine','classic 0: analytic sine','classic 1: analytic triangle'],
        'dsp_equivalence':'not established; these are external sampled captures',
        'container_note':'Some source RIFF sizes overstate file length by four bytes; all individual chunks/data lengths are validated against actual bytes.',
        'ti_table_count':100,'classic_wave_count':64,'sampled_ti_frames':sum(len(table) for key,table in tables.items() if key),
        'ti_frame_count_histogram':dict(sorted(Counter(len(table) for key,table in tables.items() if key).items())),
        'records':records}
    for name in ('ti-wavetables.vwt','classic-waveforms.vcw'):
        manifest[name+'_sha256']=hashlib.sha256((output/name).read_bytes()).hexdigest()
    (output/'wave-analysis.json').write_text(json.dumps(manifest,indent=2,allow_nan=False)+'\n')
    return manifest


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('archive',type=Path);parser.add_argument('output',type=Path)
    args=parser.parse_args();report=prepare(args.archive,args.output)
    print(json.dumps({k:report[k] for k in ['ti_table_count','classic_wave_count','sampled_ti_frames','ti_frame_count_histogram','dsp_equivalence']},indent=2))


if __name__=='__main__':main()
