#!/usr/bin/env python3
"""Run independent native/firmware checks using a user-provided archive.

Requires Python 3.9+ and a C++17 compiler. Reconstructed firmware stays in a
temporary directory and is not written into the source package.
"""
import argparse
import json
from pathlib import Path
import subprocess
import tempfile
import inspect_firmware as fw
import reconstruct_dsp as dsp


def main():
    parser=argparse.ArgumentParser()
    parser.add_argument('firmware',type=Path)
    args=parser.parse_args()
    root=Path(__file__).resolve().parent
    with tempfile.TemporaryDirectory(prefix='virion-verification-') as temp:
        temp=Path(temp)
        subprocess.run(['python3',str(root/'inspect_firmware.py'),str(args.firmware.resolve()),
                        '--output',str(temp/'parsed'),'--private-images'],check=True,stdout=subprocess.DEVNULL)
        binary=temp/'verify-native'
        subprocess.run(['g++','-std=c++17','-O2','-Wall','-Wextra','-Werror','-pedantic',
                        str(root/'verify_native.cpp'),'-o',str(binary)],check=True)
        tables=[[int(v) for v in line.split()] for line in subprocess.check_output([str(binary)],text=True).splitlines()]
        if len(tables)!=2 or any(len(table)!=65 for table in tables):
            raise ValueError('Invalid native table output')
        streams={}
        for name in ('vti','vti_2','vti_snow'):
            words=[int(w,16) for w in (temp/'parsed/private'/name/'command.words').read_text().split()]
            records,memory=dsp.reconstruct(words)
            if len(records)!=17 or records[-1]['entry_address']!=0xd0c:
                raise ValueError('Firmware loader structure differs from inspected release')
            streams[name]=words
            if name=='vti_2':
                for table,base in zip(tables,(0x5ba8a,0x5bacb)):
                    reference=[memory['EXTERNAL'][base+i] for i in range(65)]
                    if table!=reference:raise ValueError('Native/firmware table mismatch')
        if streams['vti']!=streams['vti_2']:raise ValueError('TI/TI2 DSP streams differ')
        rejected=0
        for bad in (b'',b'FORM'+(99).to_bytes(4,'big'),b'FORM'+(3).to_bytes(4,'big')+b'abc'):
            try:fw.chunks(bad)
            except ValueError:rejected+=1
            else:raise ValueError('Malformed FORM accepted')
        for bad in ([8,0,1],[0,0,2,1],[4,0,1,42]):
            try:dsp.reconstruct(bad)
            except ValueError:rejected+=1
            else:raise ValueError('Malformed command accepted')
    print(json.dumps({'native_analytic_checks':'PASS','firmware_lookup_entries_matching_exactly':130,
                      'models_with_complete_command_parse':3,'malformed_inputs_rejected':rejected,
                      'audio_equivalence':'not tested','MPC_performance':'not tested'},indent=2))


if __name__=='__main__':main()
