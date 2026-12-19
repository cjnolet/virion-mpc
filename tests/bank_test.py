import importlib.util
from pathlib import Path
import tempfile
import unittest
from zipfile import ZipFile

ROOT=Path(__file__).resolve().parents[1]
spec=importlib.util.spec_from_file_location('bank',ROOT/'comparison/bank.py')
bank=importlib.util.module_from_spec(spec);spec.loader.exec_module(bank)


def single():
    payload=bytearray(512);payload[0]=11;payload[240:250]=b'Test Patch'
    data=bytearray([0xf0,0,0x20,0x33,1,0x10,0x10,1,3])+payload[:256]
    data.append(sum(data[5:])&127);data.extend(payload[256:])
    data.append(sum(data[5:])&127);data.append(0xf7)
    return data


class BankTests(unittest.TestCase):
    def test_decode_readdress(self):
        data=single();name,payload=bank.decode_single(data)
        self.assertEqual(name,'Test Patch');self.assertEqual(len(payload),512)
        remapped=bank.edit_buffer(data)
        self.assertEqual(remapped[7:9],b'\x00\x40')
        self.assertEqual(bank.decode_single(remapped),(name,payload))
        self.assertEqual(data[7:9],b'\x01\x03')

    def test_malformed(self):
        for index in (0,6,30,265,300,522,523):
            data=single();data[index]^=1
            with self.assertRaises(ValueError):bank.decode_single(data)
        with self.assertRaises(ValueError):bank.decode_single(single()[:-1])
        with self.assertRaises(ValueError):list(bank.messages('broken.syx',b'bad'))
        with self.assertRaises(ValueError):list(bank.messages('broken.syx',single()[:-1]))

    def test_catalog_and_coverage(self):
        with tempfile.TemporaryDirectory() as temp:
            path=Path(temp);archive=path/'bank.zip'
            with ZipFile(archive,'w') as output:
                output.writestr('bank.syx',single()+single())
                output.writestr('__MACOSX/._bank.syx',b'ignored')
            manifest=bank.catalog(archive,path/'out')
            self.assertEqual(len(manifest['patches']),2)
            self.assertEqual(manifest['patches'][0]['id'],'bank01-patch000')
            self.assertEqual(manifest['patches'][1]['id'],'bank01-patch001')
            self.assertEqual(manifest['patches'][0]['native_mapping_status'],
                             'not_available_parameter_and_effect_calibration_required')
            self.assertTrue((path/'out/bank-manifest.json').exists())
        payload=bytearray(512);payload[286]=2;payload[504]=3
        self.assertEqual(bank.features(payload)['unsupported_engine_features'],['oscillator_1_wavetable','unison'])


if __name__=='__main__':unittest.main()
