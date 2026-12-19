import importlib.util
from pathlib import Path
import struct
import tempfile
import unittest
from zipfile import ZipFile

import numpy as np

ROOT=Path(__file__).resolve().parents[1]
spec=importlib.util.spec_from_file_location('wave_import',ROOT/'comparison/wavetables.py')
wave_import=importlib.util.module_from_spec(spec);spec.loader.exec_module(wave_import)


def wav(samples,header_delta=0):
    def chunk(tag,value):return tag+struct.pack('<I',len(value))+value+(b'\0' if len(value)&1 else b'')
    size=samples.shape[1]
    body=b'WAVE'+chunk(b'fmt ',struct.pack('<HHIIHH',3,1,44100,176400,4,32))+chunk(b'clm ',f'<!>{size} 00000000 wavetable'.encode())+chunk(b'data',samples.astype('<f4').tobytes())
    return b'RIFF'+struct.pack('<I',len(body)+header_delta)+body


class WaveImportTests(unittest.TestCase):
    def test_frame_blend_diagnostic_keeps_independent_spectral_content(self):
        phase=np.arange(64)*2*np.pi/64
        first=np.sin(phase);last=np.cos(phase)
        linear=np.array([first,.7*first+.3*last,last])
        original=linear.copy()
        report=wave_import.describe(linear)
        self.assertLess(report['neighbor_convex_blend_residual_max'],1e-12)
        np.testing.assert_array_equal(linear,original)
        independent=np.array([first,np.sin(3*phase),last])
        self.assertGreater(wave_import.describe(independent)['neighbor_convex_blend_residual_median'],1)
        self.assertNotIn('neighbor_convex_blend_residual_median',wave_import.describe(linear[:2]))

    def test_original_float_values_and_frame_metadata(self):
        samples=np.linspace(-.9,.8,128,dtype='<f4').reshape(2,64)
        for delta in (0,4):
            rate,actual=wave_import.float_wave(wav(samples,delta))
            self.assertEqual(rate,44100);np.testing.assert_array_equal(actual,samples)
            self.assertEqual(actual.tobytes(),samples.tobytes())
        with self.assertRaises(ValueError):wave_import.float_wave(wav(samples)[:-1])
        with self.assertRaises(ValueError):wave_import.float_wave(wav(samples,8))
        bad=samples.copy();bad[0,0]=np.nan
        with self.assertRaises(ValueError):wave_import.float_wave(wav(bad))

    def test_complete_catalog_and_preserved_sample_payloads(self):
        samples=np.sin(np.arange(64,dtype=np.float64)*2*np.pi/64).astype('<f4').reshape(1,64)
        with tempfile.TemporaryDirectory() as temp:
            temp=Path(temp);archive=temp/'test.zip'
            with ZipFile(archive,'w') as source:
                source.writestr('Read Me.txt','Personal local test fixture.\r\n')
                for identity in range(1,100):source.writestr(f'Virus TI Wavetables/{identity:02} Test.wav',wav(samples*identity/100,4))
                for identity in range(3,65):source.writestr(f'Virus Classic Waveforms/Wave {identity:02}.wav',wav(samples,4))
            manifest=wave_import.prepare(archive,temp/'out')
            self.assertEqual(manifest['ti_table_count'],100);self.assertEqual(manifest['classic_wave_count'],64)
            raw=(temp/'out/ti-wavetables.vwt').read_bytes()
            self.assertEqual(raw[:8],b'VirionWT')
            offset=20
            for identity in range(100):
                actual,count=struct.unpack_from('<HH',raw,offset);offset+=4
                self.assertEqual((actual,count),(identity,1))
                frame=raw[offset:offset+256];offset+=256
                if identity:self.assertEqual(frame,(samples*identity/100).astype('<f4').tobytes())
            self.assertEqual(offset,len(raw))
            self.assertTrue((temp/'out/source-notice.txt').exists())


if __name__=='__main__':unittest.main()
