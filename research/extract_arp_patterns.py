#!/usr/bin/env python3
"""Extract TI arp pattern data from a user's reconstructed loader stream.

Generated pattern data remains local; no firmware or recovered code is emitted.
"""
import argparse
from pathlib import Path
from reconstruct_dsp import reconstruct


def extract(words):
    _, memory = reconstruct(words)
    program = {**memory['EXTERNAL'], **memory['P']}
    data = {**memory['EXTERNAL'], **memory['X']}
    candidates = []
    for address in program:
        if [program.get(address+i) for i in (0,2,3,5)] != [0x56f400,0x0110c2,0x44f400,0x200045]: continue
        start, end = program[address+1], program[address+4]
        if end-start != 63: continue
        patterns = [[]]
        try:
            for index in range(1,64):
                pointer = data[start+index]; steps=[]
                for _ in range(512):
                    length = data[pointer]
                    if length == 0xff0000: break
                    steps.append((length,data[pointer+1],min(data[pointer+2]>>16,127)))
                    pointer += 3
                else: raise ValueError('Oversized pattern')
                if not steps or not sum(step[1] for step in steps): raise ValueError('Empty pattern')
                patterns.append(steps)
        except (KeyError,ValueError): continue
        candidates.append(patterns)
    if len(candidates) != 1: raise ValueError('Expected one complete TI 64-pattern table')
    return candidates[0]


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('command_words',type=Path);parser.add_argument('output',type=Path)
    args=parser.parse_args()
    words=[int(word,16) for word in args.command_words.read_text().split()]
    patterns=extract(words)
    lines=['VirionArpPatterns 1','64']
    for index,steps in enumerate(patterns):
        lines.append(f'{index} {len(steps)}')
        lines.extend(' '.join(map(str,step)) for step in steps)
    args.output.write_text('\n'.join(lines)+'\n')
    print(f'Extracted {len(patterns)-1} factory patterns; slot 0 is the patch user pattern')


if __name__=='__main__':main()
