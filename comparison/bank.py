#!/usr/bin/env python3
"""Catalog a local TI MIDI/SysEx bank and stage edit-buffer dumps for references.

This validates framing and both checksums. Translation lives in the native
importer; feature flags here track unvalidated TI equivalence, not whether an
approximate native implementation exists.
"""
import argparse
from collections import Counter
from io import BytesIO
import hashlib
import json
from pathlib import Path
from zipfile import ZipFile

import mido


MODE_NAMES = ['classic', 'hypersaw', 'wavetable', 'wave_pwm', 'grain_simple',
              'grain_complex', 'formant_simple', 'formant_complex']


def decode_single(message):
    data = bytes(message)
    if len(data) != 524 or data[:5] != b'\xf0\x00\x20\x33\x01' or data[-1] != 0xf7 or data[6] != 0x10:
        raise ValueError('Expected a TI 512-byte single-preset SysEx dump')
    if any(value > 127 for value in data[1:-1]):
        raise ValueError('Non-MIDI data byte in SysEx')
    if sum(data[5:265]) & 127 != data[265] or sum(data[5:522]) & 127 != data[522]:
        raise ValueError('TI preset checksum mismatch')
    payload = data[9:265] + data[266:522]
    name = payload[240:250].decode('ascii').rstrip()
    if not name or any(ord(char) < 32 or ord(char) > 126 for char in name):
        raise ValueError('Invalid TI patch name')
    return name, payload


def edit_buffer(message):
    decode_single(message)
    data = bytearray(message)
    data[7], data[8] = 0, 0x40
    data[265] = sum(data[5:265]) & 127
    data[522] = sum(data[5:522]) & 127
    return bytes(data)


def features(payload):
    modes = [payload[256+30], payload[256+35]]
    unsupported = []
    for index, mode in enumerate(modes, 1):
        if mode != 0:
            unsupported.append(f'oscillator_{index}_{MODE_NAMES[mode] if mode < 8 else "unknown_mode"}')
    for condition, label in [(payload[384+120] > 0, 'unison'),
                             (payload[128+1] > 0, 'arpeggiator'),
                             (payload[128+41] > 0, 'third_oscillator'),
                             (payload[28] > 0, 'oscillator_sync'),
                             (payload[27] > 0, 'oscillator_fm'),
                             (payload[128+39] > 0, 'vocoder')]:
        if condition: unsupported.append(label)
    return {'oscillator_models': [MODE_NAMES[m] if m < 8 else f'unknown_{m}' for m in modes],
            'unison_raw': payload[384+120], 'arp_mode_raw': payload[129],
            'unsupported_engine_features': unsupported,
            'feature_classification_scope': 'TI equivalence unvalidated; approximate native implementations may exist',
            'native_mapping_status': 'partial_native_mapping_sound_matching_unvalidated'}


def messages(name, raw):
    if name.lower().endswith('.mid'):
        midi = mido.MidiFile(file=BytesIO(raw))
        for track in midi.tracks:
            for event in track:
                if event.type == 'sysex': yield bytes([0xf0, *event.data, 0xf7])
    elif name.lower().endswith('.syx'):
        position = 0
        while position < len(raw):
            if raw[position] != 0xf0: raise ValueError('Unexpected bytes between SysEx dumps')
            end = raw.find(b'\xf7', position+1)
            if end < 0: raise ValueError('Truncated SysEx')
            yield raw[position:end+1]
            position = end+1
    else:
        raise ValueError('Expected .mid or .syx')


def catalog(archive, output):
    if archive.stat().st_size > 32*1024*1024: raise ValueError('Bank archive exceeds 32 MiB')
    if archive.suffix.lower() == '.zip':
        with ZipFile(archive) as source:
            entries = []
            for item in source.infolist():
                if item.filename.startswith('__MACOSX/') or Path(item.filename).suffix.lower() not in ('.mid','.syx'): continue
                if item.file_size > 16*1024*1024: raise ValueError('Bank entry exceeds 16 MiB')
                entries.append((item.filename, source.read(item)))
    else:
        entries = [(archive.name, archive.read_bytes())]
    prepared = []
    for bank_number, (bank_name, raw) in enumerate(entries, 1):
        for index, message in enumerate(messages(bank_name, raw)):
            name, payload = decode_single(message)
            prepared.append((bank_number, bank_name, index, name, payload, message))
    if not prepared: raise ValueError('No TI single patches found')
    output.mkdir(parents=True, exist_ok=True)
    manifest = {'format':1, 'archive_sha256':hashlib.sha256(archive.read_bytes()).hexdigest(),
                'reference_model':'TI2', 'patches':[]}
    for bank_number, bank_name, index, name, payload, message in prepared:
        identity = f'bank{bank_number:02d}-patch{index:03d}'
        staged = edit_buffer(message)
        (output/f'{identity}.syx').write_bytes(staged)
        manifest['patches'].append({'id':identity, 'bank':bank_name, 'index':index, 'name':name,
            'source_sha256':hashlib.sha256(message).hexdigest(),
            'reference_sysex':f'{identity}.syx', 'edit_buffer_sha256':hashlib.sha256(staged).hexdigest(),
            **features(payload)})
    manifest['unsupported_feature_counts'] = dict(Counter(feature for patch in manifest['patches']
                                            for feature in patch['unsupported_engine_features']))
    (output/'bank-manifest.json').write_text(json.dumps(manifest,indent=2)+'\n')
    return manifest


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('archive',type=Path); parser.add_argument('output',type=Path)
    args=parser.parse_args()
    manifest=catalog(args.archive,args.output)
    print(json.dumps({'patches':len(manifest['patches']),
                      'unsupported_feature_counts':manifest['unsupported_feature_counts']},indent=2))


if __name__ == '__main__': main()
