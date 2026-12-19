"""Check deployable skin geometry, complete native bindings and asset sizes."""
import json
from pathlib import Path
import re
import sys
import unittest

from PIL import Image

ROOT=Path(__file__).resolve().parents[1]
PROJECT=ROOT/'mpc/Virion'


class MpcSkinTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.params=json.loads((PROJECT/'parameters.json').read_text())
        cls.layout=json.loads((PROJECT/'skin-layout.json').read_text())
        cls.tui=json.loads((PROJECT/'skins/TUI.json').read_text())['pageData']
        cls.qlinks=json.loads((PROJECT/'skins/Q-Links.json').read_text())
        cls.defs={d['key']:d['value'] for d in cls.tui['componentDefinitions']['localComponentDefinitions']}

    def test_every_parameter_has_a_touch_control_and_unique_stable_identity(self):
        seen={0}|{i for i,p in enumerate(self.params) if p.get('readonly')}
        for page in self.layout:seen.update(slot['index'] for slot in page['slots'])
        self.assertEqual(seen,set(range(len(self.params))))
        self.assertEqual(len({p['id'] for p in self.params}),len(self.params))
        fields={p['field'] for p in self.params if 'field' in p}
        self.assertEqual(len(fields),301)
        for n in range(32):
            for field in ['source','destination','amount']:self.assertIn(f'mod{n}.{field}',fields)
            for field in ['length','velocity','enabled']:self.assertIn(f'arpStep{n}.{field}',fields)

    def test_pages_and_touch_targets_fit_the_real_host_area(self):
        self.assertLessEqual(len(self.layout),32)
        for page in self.layout:
            self.assertLess(page['subtab'],8)
            for slot in page['slots']:
                x,y,w,h=(slot[k] for k in ['x','y','w','h'])
                self.assertGreaterEqual(x,0);self.assertGreaterEqual(y,0)
                self.assertLessEqual(x+w,1280);self.assertLessEqual(y+h,628)
                self.assertGreaterEqual(w,48);self.assertGreaterEqual(h,48)
            with Image.open(PROJECT/'skins'/page['background']) as im:self.assertEqual(im.size,(1280,628))
        self.assertEqual(len(self.tui['tabs']),sum(not p.get('is_more') for p in self.layout))

    def test_all_parameter_controls_have_matching_qlinks(self):
        entries=self.qlinks['Screen Mode Q-Links']['map']
        maps={(q['Tab']-1,q['SubTab']-1):q for q in entries}
        for page in self.layout:
            if page.get('is_more'):continue
            q=maps[page['function_key'],page['subtab']]
            self.assertEqual(q['Bank Direction'],page['bank_direction'])
            mapped={i for i in q['Q-Links'].values() if i>=0}
            touch={s['index'] for s in page['slots']}
            self.assertTrue(mapped<=touch)
            if page['section'] not in ('MAIN','FX','ARP'):self.assertEqual(mapped,touch)

    def test_filter_envelope_lfo_share_exactly_three_native_states(self):
        pages=[p for p in self.layout if p['section']=='SHAPE' and not p.get('is_more')]
        self.assertEqual([p['state_name'] for p in pages],['FILTER','ENVELOPE','LFO'])
        self.assertEqual([p['subtab'] for p in pages],[0,1,2])
        self.assertEqual({p['function_key'] for p in pages},{2})
        tabs=[t for t in self.tui['tabs'] if t['fnKeyIndex']==2]
        self.assertEqual([t['fnKeySubIndex'] for t in tabs],[0,1,2])
        self.assertEqual(len(self.qlinks['Screen Mode Q-Links']['map']),len(self.tui['tabs']))
        for tab in tabs[:2]:
            nodes=tab['componentDefinition']['componentsData']
            scene=next(n for n in nodes if n['componentData']['name']=='More settings')
            self.assertIn('IndexedEnabling/1/2/Local/2/details',scene['bounds']['additionalInvalidatingHandles'])
            self.assertEqual(scene['bounds']['showWhenDataModelInvalid'],'Hide')
            detail=self.defs[scene['componentData']['type']]
            self.assertTrue(any(n['componentData']['name']=='More background' for n in detail['componentsData']))
            self.assertEqual(sum(n['componentData']['name'] in ('MORE  >','<  BACK') for n in nodes),2)

    def test_native_size_images_and_frames_match_their_widgets(self):
        def walk(node):
            if isinstance(node,dict):
                if 'componentData' in node:
                    cd=node['componentData'];bounds=[float(v) for v in node['bounds']['bounds'].split()]
                    if cd['type']=='Knob' and 'filmStrip' in cd['data']:
                        data=cd['data']
                        with Image.open(PROJECT/'skins'/data['filmStrip']) as im:
                            self.assertEqual(im.width,bounds[2]);self.assertEqual(im.height/data['numFrames'],bounds[3])
                    elif cd['type']=='Button':
                        for key in ['onImage','offImage']:
                            with Image.open(PROJECT/'skins'/cd['data'][key]) as im:self.assertEqual(im.size,tuple(bounds[2:]))
                for value in node.values():walk(value)
            elif isinstance(node,list):
                for value in node:walk(value)
        walk(self.tui)

    def test_overlay_duplicate_version_keys_survive_generation(self):
        text=(PROJECT/'skins/TUI.json').read_text()
        self.assertRegex(text,r'"version": 2,\s*"version": 1,\s*"actions"')
        self.assertRegex(text,r'"version": 1,\s*"version": 1,\s*"actions"')


if __name__=='__main__':unittest.main()
