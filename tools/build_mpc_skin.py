#!/usr/bin/env python3
"""Build actual MPC TUI/Q-Link skins and exact-size previews from one layout.

Requires Pillow and the external MPC Plugin SDK (MIT). No generated concept
image is used as a screenshot background: every control is a live parameter.
"""
import argparse
import html
import json
import math
from pathlib import Path
import re
import sys
from types import SimpleNamespace
import mpc_extra_panels

from PIL import Image, ImageDraw, ImageFont

ROOT=Path(__file__).resolve().parents[1]
PROJECT=ROOT/'mpc/Virion'
BG='#141517';PANEL='#212225';EDGE='#393b40';WHITE='#f4f3ef';MUTED='#aeb0b7';RED='#ed2443'


def font(size,bold=False):
    candidates=[Path('/System/Library/Fonts/Supplemental')/('Arial Bold.ttf' if bold else 'Arial.ttf'),
                Path('/usr/share/fonts/truetype/dejavu')/('DejaVuSans-Bold.ttf' if bold else 'DejaVuSans.ttf')]
    for path in candidates:
        if path.exists():return ImageFont.truetype(str(path),size)
    return ImageFont.load_default(size=size)


def norm(p):
    if p['kind']=='log':return math.log(p['default']/p['min'])/math.log(p['max']/p['min'])
    return ((p['default']-p['min'])/(p['max']-p['min']))**p.get('skew',1)


def value(p):
    if p.get('menuChoices'):return p['menuChoices'][round((p['default']-p['min'])/(p['max']-p['min'])*(len(p['menuChoices'])-1))]
    if p['kind']=='choice':return p['choices'][round(p['default'])]
    if p['kind']=='bool':return 'ON' if p['default'] else 'OFF'
    number=p['default']
    text=f'{number:.2f}'.rstrip('0').rstrip('.') if number!=int(number) else str(int(number))
    return text+(' '+p['unit'] if p['unit'] else '')


def build_pages(parameters):
    table={p['id']:i for i,p in enumerate(parameters)}
    used={i for i,p in enumerate(parameters) if p.get('readonly') or p['id'].startswith('browser.')};pages=[]
    def page(section,title,keys,kind='grid'):
        indices=[table[k] if k is not None else None for k in keys]
        used.update(i for i in indices if i is not None)
        pages.append(dict(section=section,title=title,params=indices,kind=kind))
    page('MAIN','PERFORMANCE MACROS',[f'macro.{k}' for k in ['brightness','resonance','movement','character','attack','release','space','width']],'macros')
    used.add(table['gain']) # real master control is repeated in each page header
    page('OSC','OSCILLATORS',[
        'oscillator1Semitones','pulseWidth','classic0.shape','wavetable0.position',
        'oscillator2Semitones','detuneCents','pulseWidth2','wavetable1.position',
        'oscillator3Semitones','oscillator3DetuneCents','oscillator3Level','wavetable2.position'],'oscillators')
    used.update(table[f'oscillator{i}'] for i in (1,2,3))
    page('OSC','WAVETABLES',[key for i in range(3) for key in [f'wavetable{i}.id',f'wavetable{i}.interpolate',f'classic{i}.id',f'classic{i}.shape']],'oscillators')
    other=[p['id'] for i,p in enumerate(parameters) if i not in used and p['id'] not in ('ti2ClassicFilters','ti2Serial6','analogDriveRaw') and
           not p['id'].startswith(('ti2Amplitude','amplitude','filter','mod','lfo','arp','effects','cutoff','resonance','keyTracking','velocityToCutoff','pan'))]
    for start in range(0,len(other),16):page('OSC','OSC COMMON',other[start:start+16])
    page('FILTER','DUAL FILTERS',[
        'cutoffHz','resonanceQ','filter1Mode',None,'cutoff2Hz','resonance2Q','filter2Mode',None],'filterpanels')
    page('FILTER','FILTER COMMON',['filterRouting','filterBalance','filterEnvelopeOctaves','keyTracking','velocityToCutoff','pan','ti2ClassicFilters','ti2Serial6','analogDriveRaw'])
    page('ENV','FOUR ENVELOPES',[prefix+'.'+stage for prefix in ['amplitude','filterEnvelope','modEnvelope0','modEnvelope1'] for stage in ['attack','decay','sustain','release']],'envelopepanels')
    page('ENV','AMPLITUDE DETAIL',['amplitudeVelocityAmount','ti2Amplitude',None,None]+[f'ti2Amplitude{i}' for i in range(5)])
    page('LFO','LOW FREQUENCY OSCILLATORS',[f'lfo{i}.{s}' for i in range(2) for s in ['waveform','rateHz','tempoSync','beatsPerCycle']],'lfopanels')
    for start in range(0,32,4):
        page('MOD',f'MODULATION {start+1:02d} - {start+4:02d}',[f'mod{i}.{s}' if s else None for i in range(start,start+4) for s in ['source','destination','amount',None]],'modlist')
    page('FX','STEREO EFFECTS',[
        'effects.drive','effects.distortionMix',None,None,
        'effects.chorusRateHz','effects.chorusDepthMs','effects.chorusMix',None,
        'effects.delaySeconds','effects.delayFeedback','effects.delayMix','effects.delaySync',
        'effects.delayBeats','effects.reverbSize','effects.reverbDamping','effects.reverbMix'],'effectpanels')
    page('ARP','ARPEGGIATOR',[
        'arpeggiator.mode','arpeggiator.clock','arpeggiator.octaves','arpeggiator.hold',
        'arpeggiator.noteLength','arpeggiator.swing','arpeggiator.userLength','arpeggiator.pattern',
        'arpeggiator.tempoSync','arpeggiator.tempo']+[f'arpStep{i}.{field}' for i in range(32) for field in ['length','velocity','enabled']],'arpgrid')
    missing=set(range(len(parameters)))-used
    if missing:raise ValueError('Unplaced parameters: '+str([parameters[i]['id'] for i in missing]))
    assert len(pages)<=32
    return pages


def group_shape_tabs(ui,tabs,qlinks,layout,define,label):
    """Three native substates, with secondary settings in local More scenes."""
    def get(node,key):return next(v for k,v in node if k==key)
    def put(node,key,value):
        for i,(k,_) in enumerate(node):
            if k==key:node[i]=(k,value);return
        node.append((key,value))
    sections=['MAIN','OSC','SHAPE','MOD','FX','ARP']
    details={'FILTER COMMON':'DUAL FILTERS','AMPLITUDE DETAIL':'FOUR ENVELOPES'}
    bytitle={page['title']:i for i,page in enumerate(layout)}
    for detail,title in details.items():
        parent=bytitle[title];extra=bytitle[detail]
        root=get(tabs[parent],'componentDefinition');children=get(root,'componentsData')
        handle='Local/2/details'
        for node in children:mpc_extra_panels.when(node,'IndexedEnabling/0/2/'+handle,ui)
        # The detail scene keeps every original control and its background.
        key='MoreScene'+str(parent)
        definitions=get(tabs[extra],'componentDefinition')
        define(key,get(definitions,'componentsData'),[])
        # Preserve the scene artwork and make the scene opaque.
        # define() appends to the shared native component definitions.
        scene=ui.entry('More settings',key,ui.obj(('version',1),('handleName','Data')),
                       '0 0 1280 628','Children','Hide','Always',
                       invalidating=['IndexedEnabling/1/2/'+handle])
        # A background Image is emitted first inside the scene, at native size.
        get(definitions,'componentsData').insert(0,ui.entry('More background','Image',
            ui.obj(('version',2),('imageType','Regular'),('colour','0'),('image',layout[extra]['background'])),
            '0 0 1280 628','No','Show','Always'))
        children.append(scene)
        for state,text in [(0,'MORE  >'),(1,'<  BACK')]:
            button='ShapeDetails'+str(parent)+str(state)
            define(button,[label('caption',text,'0 0 150 48',21,'fff4f3ef',align='horizontallyCentred verticallyCentred')],
                [ui.action('Mouse Down','Toggle Switch',handle),ui.action('Enter Pressed','Toggle Switch',handle)])
            children.append(ui.entry(text,button,ui.obj(('version',1),('handleName',handle)),
                '744 12 150 48','Yes','Hide','Always',invalidating=[f'IndexedEnabling/{state}/2/'+handle]))
        # Secondary controls stay available by touch and the data wheel.
        put(tabs[parent],'qlinkBoundsData',[])
        layout[parent]['qlink_rects']=[]
        layout[extra]['is_more']=True
    kept_tabs=[];kept_qlinks=[];counts={}
    for tab,q,page in zip(tabs,qlinks,layout):
        original=page['section'];section='SHAPE' if original in ('FILTER','ENV','LFO') else original
        page['section']=section;page['function_key']=sections.index(section)
        if page.get('is_more'):
            page['subtab']=0 if original=='FILTER' else 1
            continue
        sub=counts.get(section,0);counts[section]=sub+1;page['subtab']=sub
        put(tab,'fnKeyIndex',sections.index(section));put(tab,'fnKeySubIndex',sub)
        if section=='SHAPE':
            put(tab,'tabName',['FLT/ENV/LFO','ENVELOPE','LFO'][sub])
            page['state_name']=['FILTER','ENVELOPE','LFO'][sub]
        put(q,'Tab',sections.index(section)+1);put(q,'SubTab',sub+1)
        kept_tabs.append(tab);kept_qlinks.append(q)
    return kept_tabs,kept_qlinks,sections


def make_assets(out):
    for size in (64,80,112,132):
        for bipolar in (False,True):
            strip=Image.new('RGBA',(size,size*127))
            for frame in range(127):
                scale=2;im=Image.new('RGBA',(size*scale,size*scale));d=ImageDraw.Draw(im)
                b=(8,8,size*scale-8,size*scale-8)
                d.ellipse((15,18,size*scale-6,size*scale-3),fill='#0a0b0d')
                d.ellipse(b,fill='#292b2f',outline='#51545a',width=2)
                d.arc(b,135,405,fill='#3c3e44',width=10)
                angle=135+270*frame/126
                start=270 if bipolar else 135
                if abs(angle-start)>.1:d.arc(b,min(angle,start),max(angle,start),fill=RED,width=10)
                center=size
                a=math.radians(angle);r=size*.65
                d.line((center+math.cos(a)*r*.72,center+math.sin(a)*r*.72,center+math.cos(a)*r,center+math.sin(a)*r),fill=WHITE,width=4)
                im=im.resize((size,size),Image.Resampling.LANCZOS)
                strip.paste(im,(0,frame*size))
            strip.save(out/f'knob-{size}-{"bi" if bipolar else "uni"}.png')
    for width in (268,190,128,100):
        strip=Image.new('RGBA',(width,40*127))
        for frame in range(127):
            im=Image.new('RGBA',(width,40));d=ImageDraw.Draw(im)
            d.rounded_rectangle((0,0,width-1,39),radius=6,fill='#16171a',outline='#43464d')
            x=8+round(frame/126*(width-20))
            d.rounded_rectangle((8,17,max(9,x),23),radius=2,fill=RED)
            d.rounded_rectangle((x-4,8,x+4,32),radius=2,fill=WHITE)
            strip.paste(im,(0,frame*40))
        strip.save(out/f'fader-{width}.png')
    for on in (False,True):
        im=Image.new('RGBA',(268,48));d=ImageDraw.Draw(im)
        d.rounded_rectangle((0,0,267,47),radius=6,fill='#9f1830' if on else '#292c31',outline=RED if on else '#5b5e66',width=2)
        d.text((134,24),'ON' if on else 'OFF',font=font(22,True),anchor='mm',fill=WHITE)
        im.save(out/f'toggle-{"on" if on else "off"}.png')
    for name,width,height,colour in [('wave-point.png',4,112,RED),('lfo-point.png',6,112,RED),('filter-red.png',6,156,RED),('filter-grey.png',6,156,'#d2d4db')]:
        strip=Image.new('RGBA',(width,height*128))
        for frame in range(128):
            d=ImageDraw.Draw(strip);y=frame*height+round((1-frame/127)*(height-3))+1
            d.line((0,y,width-1,y),fill=colour,width=2)
        strip.save(out/name)
    for n,colour in [('red',RED),('grey','#d2d4db')]:
        im=Image.new('RGBA',(24,24));d=ImageDraw.Draw(im);d.ellipse((2,2,21,21),fill=colour,outline=WHITE,width=2);im.save(out/f'puck-{n}.png')
    for selected in (False,True):
        im=Image.new('RGBA',(128,48));d=ImageDraw.Draw(im);d.rounded_rectangle((0,0,127,47),radius=6,fill='#a21931' if selected else '#292c31',outline=RED if selected else EDGE,width=2);im.save(out/f'graph-select-{"on" if selected else "off"}.png')


def build(sdk):
    sys.path.insert(0,str(sdk/'tools'));import gen_ui as ui
    params=json.loads((PROJECT/'parameters.json').read_text());pages=build_pages(params)
    out=PROJECT/'skins';out.mkdir(exist_ok=True)
    previews=PROJECT/'build/previews';previews.mkdir(parents=True,exist_ok=True)
    make_assets(out)
    mpc_extra_panels.assets(out,font)
    definitions=[];tabs=[];qlinks=[];layout=[]
    def label(name,text,bounds,size=20,colour='ffb8bac0',kind='Text',align='left',unit=''):
        data=ui.label_data(kind,colour,size,align,text if kind=='Text' else None)
        if kind=='Value' and unit:
            data=ui.Obj([(key,f'WithSuffix[ {unit}]/Data' if key=='handleName' else val) for key,val in data])
        return ui.entry(name,'Label',data,bounds,'No','Show','Always')
    def define(name,children,actions):
        definitions.append(ui.obj(('key',name),('value',ui.component_definition(actions,children,'00000000'))))
    for name,data in [('knob overlay',ui.knob_overlay_data()),('knob bipolar',ui.knob_overlay_data(True)),('menu overlay',ui.menu_overlay_data())]:
        definitions.append(ui.obj(('key',name),('value',ui.overlay_component('MenuOverlay' if name=='menu overlay' else 'KnobOverlay',data,'ff141517'))))
    section_names=list(dict.fromkeys(p['section'] for p in pages));subcounts={}
    def control(index,x,y,w,h,style='normal',caption=None):
        p=params[index];key=f'p{index}-{style}';exists=any(k==key for k in defined)
        if not exists:
            defined.add(key)
            title=caption or p['name']
            bipolar=p['min']<0
            overlay='menu overlay' if p['kind'] in ('choice','bool') else 'knob bipolar' if bipolar else 'knob overlay'
            children=[]
            if p['kind']=='choice' or p.get('menuChoices'):
                children=[label('name',title,f'10 0 {w-20} 24',16 if style=='compact' else 19),label('value',None,f'10 26 {w-56} {h-28}',20 if style=='compact' else 24,'fff4f3ef','Value'),label('arrow','v',f'{w-38} 26 28 {h-28}',20,'fff4f3ef')]
            elif style=='macro':
                children=[label('name',title.upper(),f'0 0 {w} 32',24,'fff4f3ef',align='horizontallyCentred verticallyCentred'),
                    ui.entry('dial','Knob',ui.knob_filmstrip_data('knob-112-uni.png',127),f'{(w-112)//2} 30 112 112','No','Show','Always'),
                    label('value',None,f'0 146 {w} 34',27,'fff4f3ef','Value',align='horizontallyCentred verticallyCentred',unit=p['unit'])]
            elif style=='compact':
                if p['kind']=='bool':
                    children=[label('name',title,'10 0 268 22',16),ui.entry('toggle','Button',ui.button_data('toggle-on.png','toggle-off.png',1,1),'10 22 268 48','Yes','Show','Always')]
                elif p['unit']=='%':
                    children=[label('name',title,'10 0 184 24',16),label('value',None,'188 0 90 24',18,'fff4f3ef','Value',align='right',unit=p['unit']),ui.entry('fader','Knob',ui.knob_filmstrip_data('fader-268.png',127,'Horizontal'),'10 26 268 40','No','Show','Always')]
                else:
                    children=[ui.entry('dial','Knob',ui.knob_filmstrip_data(f'knob-64-{"bi" if bipolar else "uni"}.png',127),'4 3 64 64','No','Show','Always'),label('name',title,'80 0 200 32',17),label('value',None,'80 36 200 30',22,'fff4f3ef','Value',unit=p['unit'])]
            elif style=='envmini':
                children=[label('name',title.split()[-1].upper(),'0 0 136 18',15,'ffb8bac0',align='horizontallyCentred verticallyCentred'),ui.entry('dial','Knob',ui.knob_filmstrip_data('knob-64-uni.png',127),'36 20 64 64','No','Show','Always'),label('value',None,'0 84 136 20',17,'fff4f3ef','Value',align='horizontallyCentred verticallyCentred',unit=p['unit'])]
            elif style=='envelope':
                children=[label('name',title.split()[-1].upper(),f'0 6 {w} 28',19),
                    ui.entry('fader','Knob',ui.knob_filmstrip_data('fader-190.png',127,'Horizontal'),'4 42 190 40','No','Show','Always'),
                    label('value',None,f'0 84 {w} 28',22,'fff4f3ef','Value',align='horizontallyCentred verticallyCentred',unit=p['unit'])]
            elif p['kind']=='bool':
                children=[label('name',title,f'10 2 {w-20} 40',20),
                    ui.entry('toggle','Button',ui.button_data('toggle-on.png','toggle-off.png',1,1),'10 52 268 48','Yes','Show','Always')]
            elif (p['unit']=='%' and not p['id'].startswith(('amplitude','ti2Amplitude','filterEnvelope','modEnvelope'))) or p['id'].startswith('arpStep'):
                children=[label('name',title,f'10 0 {w-20} 32',20),
                    ui.entry('fader','Knob',ui.knob_filmstrip_data('fader-268.png',127,'Horizontal'),'10 38 268 40','No','Show','Always'),
                    label('value',None,f'10 80 {w-20} 30',24,'fff4f3ef','Value',align='right',unit=p['unit'])]
            else:
                children=[ui.entry('dial','Knob',ui.knob_filmstrip_data(f'knob-80-{"bi" if bipolar else "uni"}.png',127),'4 22 80 80','No','Show','Always'),
                    label('name',title,f'94 8 {w-104} 48',19),
                    label('value',None,f'94 64 {w-104} 36',25,'fff4f3ef','Value',unit=p['unit'])]
            focus=ui.entry('focus','Focus',ui.focus_data('ffed2443'),f'0 0 {w} {h}','No','Show','WhenFocussed')
            actions=[ui.action('Mouse Down','Q-Link','Data'),ui.action('Mouse Down','Show Overlay','Data','menu overlay'),ui.action('Enter Pressed','Show Overlay','Data','menu overlay')] if p['kind']=='choice' or p.get('menuChoices') else ui.control_actions(overlay)
            define(key,[focus]+children,actions)
        return ui.entry(p['name'],key,ui.obj(('version',1),('handleName','Data')),f'{x} {y} {w} {h}','Yes','Hide','Always',remap=[('Data',f'Parameter {index}')])
    defined=set()
    byid={p['id']:i for i,p in enumerate(params)}
    def graph_image(name,file,bounds,index):
        return ui.entry(name,'Image',ui.obj(('version',2),('imageType','FilmStrip'),('colour','0'),('image',file),('numFrames',128),('handleName',f'Parameter {index}')),bounds,'No','Show','Always')
    for pi,page in enumerate(pages):
        section=page['section'];sub=subcounts.get(section,0);subcounts[section]=sub+1
        assert sub<8
        surface=Image.new('RGB',(1280,628),BG);d=ImageDraw.Draw(surface)
        d.rectangle((0,0,1279,72),fill='#1e1f22');d.line((24,72,1256,72),fill=EDGE,width=2)
        d.text((26,22),'V I R I O N',font=font(26,True),fill=WHITE)
        d.rectangle((25,56,187,59),fill=RED)
        d.text((226,25),page['title'],font=font(22,True),fill=WHITE)
        d.text((25,603),'FREQHEADS   /   NATIVE ENGINE',font=font(14),fill=MUTED)
        d.text((1256,603),f'{section}   {sub+1:02d}    |    DOUBLE-TAP TO EDIT',font=font(14),fill=MUTED,anchor='ra')
        children=[];rects=[];slots=[];mapping={f'Q-Link {n}':-1 for n in range(1,17)}
        # Real master control, duplicated on every page. Value is bound to Parameter 0.
        master_name=f'master-{pi}'
        define(master_name,[label('name','MASTER','0 0 72 28',16),
              ui.entry('dial','Knob',ui.knob_filmstrip_data('fader-190.png',127,'Horizontal'),'76 6 190 40','No','Show','Always'),
              label('value',None,'268 0 62 40',21,'fff4f3ef','Value',align='right',unit='%')],ui.control_actions('knob overlay'))
        children.append(ui.entry('Master',master_name,ui.obj(('version',1),('handleName','Data')),'924 16 332 44','Yes','Hide','Always',remap=[('Data','Parameter 0')]))
        status_index=next(i for i,p in enumerate(params) if p['id']=='resource.status')
        status=ui.label_data('Value','fff4f3ef',18,'horizontallyCentred verticallyCentred')
        children.append(ui.entry('Resource status','Label',status,'410 590 450 32','No','Show','Always',remap=[('Data',f'Parameter {status_index}')]))
        if page['kind']=='macros':
            mpc_extra_panels.browser(SimpleNamespace(ui=ui,byid=byid,page=page,draw=d,params=params,font=font,children=children,slots=slots,mapping=mapping,define=define,label=label,definitions=definitions))
            for n,index in enumerate(page['params']):
                row,col=divmod(n,4);x=24+310*col;y=164+210*row
                d.rounded_rectangle((x-4,y-8,x+292,y+190),radius=9,fill=PANEL,outline=EDGE)
                node=control(index,x,y,288,184,'macro');mpc_extra_panels.when(node,'IndexedEnabling/0/2/Local/2/presetOpen',ui)
                children.append(node);slots.append(dict(index=index,x=x,y=y,w=288,h=184,style='macro'))
                mapping[f'Q-Link {13+col-row*4}']=index
            rects=['16 156 1234 200','16 366 1234 200']
        elif page['kind'] in ('envelopes','envelopepanels'):
            for row,title in enumerate(['AMP','FILTER','MOD 1','MOD 2']):
                panel_x=24+628*(row%2);panel_y=88+248*(row//2)
                y=panel_y
                d.rounded_rectangle((panel_x,y,panel_x+604,y+240),radius=8,fill=PANEL,outline=EDGE)
                d.text((panel_x+14,y+10),title+' ENVELOPE',font=font(21,True),fill=WHITE)
                env=ui.obj(('version',1),('envelopeType','ADSR'),('envelopeStyle','WithHeader'),('envelopeName',title),
                    ('backgroundColour','ff212225'),('scaleColour','ff393b40'),('lineColour','ffed2443'),('fillColour','35ed2443'),
                    ('highlightColour','ffffffff'),('lineWidth',2),('handleWidth',24),('handleHeight',24),('handleShape','Circle'),
                    ('handleLineWidth',2),('handleLineColour','ffffffff'),('handleFillColour','ff212225'),('handleTextColour','ffffffff'),
                    ('handleLineWidthOnPressed',2),('handleLineColourOnPressed','ffffffff'),('handleFillColourOnPressed','ffed2443'),
                    ('handleTextColourOnPressed','ffffffff'),('handleArrowLineColourOnPressed','ffffffff'),('handleArrowFillColourOnPressed','ffed2443'))
                for stage,index in zip(['attack','decay','sustain','release'],page['params'][row*4:row*4+4]):env.append((stage+'Handle',f'Parameter {index}'))
                for stage in ['attack','decay','release']:env.append((stage+'ShapeHandle','Invalid'))
                env.extend([('forceHideShapeHandles',True),('forceCurveShape',.5),('curveType','Quadratic')])
                children.append(ui.entry(title+' envelope','Envelope',env,f'{panel_x+14} {y+36} 576 92','No','Show','Always'))
                for col,index in enumerate(page['params'][row*4:row*4+4]):
                    x=panel_x+14+144*col;cy=y+130
                    children.append(control(index,x,cy,136,104,'envmini'));slots.append(dict(index=index,x=x,y=cy,w=136,h=104,style='envmini'))
                    mapping[f'Q-Link {13+col-row*4}']=index
                rects.append(f'{panel_x+10} {y+126} 576 112')
        elif mpc_extra_panels.build(SimpleNamespace(ui=ui,byid=byid,page=page,sub=sub,draw=d,params=params,font=font,children=children,slots=slots,mapping=mapping,rects=rects,define=define,label=label,control=control,graph_image=graph_image)):
            pass
        else:
            if page['kind']=='oscillators':
                for osc in range(3):
                    x=24+420*osc;wave=byid[f'oscillator{osc+1}'];tune=byid[f'oscillator{osc+1}Semitones']
                    d.rounded_rectangle((x,88,x+392,584),radius=8,fill=PANEL,outline=EDGE)
                    d.line((x+4,198,x+388,198),fill=EDGE)
                    title=f'WaveSelect{osc}'
                    if title not in defined:
                        defined.add(title)
                        define(title,[label('osc',f'OSC {osc+1}   >','8 2 96 40',19,'fff4f3ef'),label('mode',None,'112 2 266 40',20,'fff4f3ef','Value')],[ui.action('Mouse Down','Show Overlay','Data','menu overlay')])
                    children.append(ui.entry(f'Oscillator {osc+1} mode',title,ui.obj(('version',1),('handleName','Data')),f'{x} 92 392 48','Yes','Show','Always',remap=[('Data',f'Parameter {wave}')]))
                    slots.append(dict(index=wave,x=x,y=92,w=392,h=48,style='mode'))
                    mapping[f'Q-Link {16-4*osc}']=wave
                    for point in range(96):children.append(graph_image(f'Osc {osc+1} wave {point}','wave-point.png',f'{x+4+point*4} 142 4 112',byid[f'visual.wave.{osc}.{point}']))
                    for mode in range(6):
                        xp=byid[f'wavetable{osc}.position'] if mode==4 else byid[f'classic{osc}.shape'] if mode==5 else byid['pulseWidth2' if osc==1 else 'pulseWidth'] if mode==2 else wave
                        yp=byid[f'wavetable{osc}.id'] if mode==4 else byid[f'classic{osc}.id'] if mode==5 else tune
                        children.append(ui.entry(f'Osc {osc+1} visual editor mode {mode}','XYPad',ui.obj(('version',1),('xPositionHandle',f'Parameter {xp}'),('yPositionHandle',f'Invert/Parameter {yp}'),('image','puck-red.png')),f'{x+4} 142 384 112','No','Hide','Always',invalidating=[f'IndexedEnabling/{mode}/6/Parameter {wave}']))
                for n,index in enumerate(page['params']):
                    osc,row=divmod(n,4);x=76+420*osc;y=280+76*row
                    children.append(control(index,x,y,288,70,'compact'));slots.append(dict(index=index,x=x,y=y,w=288,h=70,style='compact'))
                    mapping[f'Q-Link {13+osc-4*row}']=index
                rects=[f'{74+420*osc} 278 292 302' for osc in range(3)]+['24 92 1232 48']
            if page['kind']=='filterpanels':
                for f in range(2):
                    x=24+628*f;d.rounded_rectangle((x,88,x+604,460),radius=8,fill=PANEL,outline=EDGE)
                    mode=byid[f'filter{f+1}Mode'];selector=f'FilterMode{f}'
                    define(selector,[label('filter',f'FILTER {f+1}   >','8 2 170 40',21,'fff4f3ef'),label('mode',None,'192 2 380 40',21,'fff4f3ef','Value')],[ui.action('Mouse Down','Show Overlay','Data','menu overlay')])
                    children.append(ui.entry(f'Filter {f+1} mode',selector,ui.obj(('version',1),('handleName','Data')),f'{x+6} 92 592 48','Yes','Show','Always',remap=[('Data',f'Parameter {mode}')]))
                    slots.append(dict(index=mode,x=x+6,y=92,w=592,h=48,style='mode'));mapping[f'Q-Link {5+f}']=mode
                    for db in (-60,-36,-12,0,18):
                        yy=144+round((1-(db+60)/78)*155);d.line((x+14,yy,x+590,yy),fill=EDGE)
                    for freq in (20,100,1000,10000,18000):
                        xx=x+14+round(math.log(freq/20)/math.log(900)*576);d.line((xx,144,xx,300),fill=EDGE);d.text((xx,304),str(freq//1000)+'k' if freq>=1000 else str(freq),font=font(12),fill=MUTED,anchor='ma')
                    for point in range(96):children.append(graph_image(f'Filter {f+1} response {point}','filter-red.png' if f==0 else 'filter-grey.png',f'{x+14+point*6} 144 6 156',byid[f'visual.filter.{f}.{point}']))
                    cutoff=byid['cutoff2Hz' if f else 'cutoffHz'];reso=byid['resonance2Q' if f else 'resonanceQ']
                    children.append(ui.entry(f'Filter {f+1} cutoff resonance editor','XYPad',ui.obj(('version',1),('xPositionHandle',f'Parameter {cutoff}'),('yPositionHandle',f'Invert/Parameter {reso}'),('image',f'puck-{"grey" if f else "red"}.png')),f'{x+14} 144 576 156','No','Show','Always'))
                    for col,index in enumerate([cutoff,reso]):
                        xx=x+6+302*col
                        children.append(control(index,xx,330,288,110));slots.append(dict(index=index,x=xx,y=330,w=288,h=110,style='normal'));mapping[f'Q-Link {13+f-4*col}']=index
                    rects.append(f'{x-4} 84 612 364')
            if page['kind']=='filtergraph':
                d.text((28,94),'STATIC RESPONSE  ·  RED: FILTER 1   GREY: FILTER 2',font=font(17,True),fill=WHITE)
                for i in range(2):
                    children.append(ui.entry(f'Edit filter {i+1}','Button',ui.button_data('graph-select-on.png','graph-select-off.png',i,2),f'{980+140*i} 82 128 48','No','Show','Always',remap=[('Data','Local/2/filterEdit')]))
                    children.append(label('edit caption',f'EDIT F{i+1}',f'{980+140*i} 88 128 36',19,'fff4f3ef',align='horizontallyCentred verticallyCentred'))
                for db in (-60,-36,-12,0,18):
                    y=144+round((1-(db+60)/78)*155);d.line((64,y,1216,y),fill=EDGE);d.text((58,y),str(db),font=font(12),fill=MUTED,anchor='rm')
                for frequency in (20,100,1000,10000,18000):
                    x=64+round(math.log(frequency/20)/math.log(900)*1152);d.line((x,144,x,300),fill=EDGE);d.text((x,308),str(frequency//1000)+'k' if frequency>=1000 else str(frequency),font=font(13),fill=MUTED,anchor='ma')
                for f in range(2):
                    for point in range(192):children.append(graph_image(f'Filter {f+1} response {point}','filter-red.png' if f==0 else 'filter-grey.png',f'{64+point*6} 144 6 156',byid[f'visual.filter.{f}.{point}']))
                    cutoff=byid['cutoff2Hz' if f else 'cutoffHz'];reso=byid['resonance2Q' if f else 'resonanceQ']
                    children.append(ui.entry(f'Filter {f+1} cutoff resonance editor','XYPad',ui.obj(('version',1),('xPositionHandle',f'Parameter {cutoff}'),('yPositionHandle',f'Invert/Parameter {reso}'),('image',f'puck-{"grey" if f else "red"}.png')),'64 144 1152 156','No','Hide','Always',invalidating=[f'IndexedEnabling/{f}/2/Local/2/filterEdit']))
            for n,index in enumerate(page['params'] if page['kind'] not in ('oscillators','filterpanels') else []):
                row,col=divmod(n,4);x=24+310*col
                compact=page['kind'] in ('oscillators','filtergraph');y=(280+76*row if page['kind']=='oscillators' else 326+80*row) if compact else 94+122*row
                if index is None:
                    if page['kind'] in ('routes','steps'):
                        d.text((x+144,y+50),('ROUTE ' if page['kind']=='routes' else 'STEP ')+f'{sub*4+row+1:02d}',font=font(25,True),fill=MUTED,anchor='mm')
                    continue
                height=70 if compact else 110
                d.rounded_rectangle((x-3,y-3,x+291,y+height+3),radius=8,fill=PANEL,outline=EDGE)
                children.append(control(index,x,y,288,height,'compact' if compact else 'normal'));slots.append(dict(index=index,x=x,y=y,w=288,h=height,style='compact' if compact else 'normal'))
                mapping[f'Q-Link {13+col-row*4}']=index
            for row in range(math.ceil(len(page['params'])/4) if page['kind'] not in ('oscillators','filterpanels') else 0):
                columns=[n%4 for n,index in enumerate(page['params']) if n//4==row and index is not None]
                if columns:
                    ry=(277+76*row if page['kind']=='oscillators' else 321+80*row) if compact else 86+122*row
                    rh=(76 if page['kind']=='oscillators' else 80) if compact else 126
                    rects.append(f'{16+310*min(columns)} {ry} {304+310*(max(columns)-min(columns))} {rh}')
        # One master touch box and all page controls fit inside the 1280 x 628 host area.
        for slot in slots:
            assert slot['x']>=0 and slot['y']>=0 and slot['x']+slot['w']<=1280 and slot['y']+slot['h']<=628
        bg=f'page-{pi:02d}.png';surface.save(out/bg)
        root=ui.component_definition([],children,'ff141517',bg_image=bg)
        tabs.append(ui.obj(('version',1),('tabName',section if sub==0 else f'{section} {sub+1}'),('fnKeyIndex',section_names.index(section)),('fnKeySubIndex',sub),('componentDefinition',root),('qlinkBoundsData',rects)))
        bank_direction='Column' if page['kind'] in ('oscillators','filterpanels','lfopanels') else 'RowTopDown'
        qlinks.append(ui.obj(('Tab',section_names.index(section)+1),('SubTab',sub+1),('Bank Direction',bank_direction),('Q-Links',ui.Obj(list(mapping.items())))))
        layout.append(dict(**page,slots=slots,background=bg,function_key=section_names.index(section),subtab=sub,qlink_rects=rects,bank_direction=bank_direction))
    tabs,qlinks,section_names=group_shape_tabs(ui,tabs,qlinks,layout,define,label)
    replacements=[ui.obj(('key',f'Parameter {i}'),('value',p.get('menuChoices',p.get('choices',['Off','On'])))) for i,p in enumerate(params) if p['kind'] in ('choice','bool') or p.get('menuChoices')]
    tui=ui.obj(('pageData',ui.obj(('version',1),('componentDefinitions',ui.obj(('version',2),('importFiles',[]),('localComponentDefinitions',definitions))),
        ('replacementStrings',replacements),('info',ui.obj(('version',1),('type','CompleteDescription'))),('tabs',tabs))))
    program={f'Q-Link {n}':n if n<=8 else 0 if n==9 else -1 for n in range(1,17)}
    q=ui.obj(('version',4),('info',ui.obj(('version',1),('type','CompleteDescription'))),('Screen Mode Q-Links',ui.obj(('version',4),('map',qlinks))),('Program Mode Q-Links',ui.Obj(list(program.items()))))
    (out/'TUI.json').write_text(ui.dump_json(tui)+'\n');(out/'Q-Links.json').write_text(ui.dump_json(q)+'\n')
    (PROJECT/'skin-layout.json').write_text(json.dumps(layout,indent=2)+'\n')
    render_previews(out,previews,layout,params,section_names)
    print(f'Built {len(tabs)} pages, {len(section_names)} sections, {len(params)} bound parameters at 1280 x 628.')


def render_previews(skins,out,pages,params,sections):
    rendered=PROJECT/'build/preview-values.json'
    actual=json.loads(rendered.read_text()) if rendered.exists() else {}
    params=[dict(p,default=actual.get('values',[p['default'] for p in params])[i]) for i,p in enumerate(params)]
    byid={p['id']:i for i,p in enumerate(params)}
    assets={}
    for p in skins.glob('*.png'):
        if not p.name.startswith('page-'):assets[p.name]=Image.open(p).convert('RGBA')
    def paste(im,name,x,y,pos=None,fh=None,frames=127):
        asset=assets[name]
        if pos is not None:
            fh=fh or asset.width;frame=min(frames-1,max(0,round(pos*(frames-1))));asset=asset.crop((0,frame*fh,asset.width,(frame+1)*fh))
        im.paste(asset,(x,y),asset)
    for n,page in enumerate(pages):
        im=Image.open(skins/page['background']).convert('RGBA');d=ImageDraw.Draw(im)
        for slot in page['slots']:
            p=params[slot['index']];x=slot['x'];y=slot['y'];w=slot['w'];style=slot['style']
            if style in ('mode','fxmini','chip','dropdown','amount','browser') or style.startswith('step.'):continue
            if style=='macro':
                d.text((x+w/2,y+14),p['name'].upper(),font=font(24,True),fill=WHITE,anchor='mm')
                paste(im,'knob-112-uni.png',x+(w-112)//2,y+30,norm(p))
                d.text((x+w/2,y+162),value(p),font=font(27),fill=WHITE,anchor='mm')
            elif p['kind']=='choice' or p.get('menuChoices'):
                d.text((x+10,y+2),p['name'],font=font(16 if style=='compact' else 19),fill=MUTED);d.text((x+10,y+30),value(p),font=font(20 if style=='compact' else 24),fill=WHITE);d.text((x+w-28,y+30),'v',font=font(20),fill=WHITE)
            elif style=='compact':
                if p['kind']=='bool':
                    d.text((x+10,y+2),p['name'],font=font(16),fill=MUTED);paste(im,'toggle-on.png' if p['default'] else 'toggle-off.png',x+10,y+22)
                elif p['unit']=='%':
                    d.text((x+10,y+2),p['name'],font=font(16),fill=MUTED);d.text((x+278,y+2),value(p),font=font(18),fill=WHITE,anchor='ra');paste(im,'fader-268.png',x+10,y+26,norm(p),40)
                else:
                    paste(im,f'knob-64-{"bi" if p["min"]<0 else "uni"}.png',x+4,y+3,norm(p));d.text((x+80,y+3),p['name'],font=font(17),fill=MUTED);d.text((x+80,y+37),value(p),font=font(22),fill=WHITE)
            elif style=='envmini':
                d.text((x+68,y+9),p['name'].split()[-1].upper(),font=font(15),fill=MUTED,anchor='mm');paste(im,'knob-64-uni.png',x+36,y+20,norm(p));d.text((x+68,y+94),value(p),font=font(17),fill=WHITE,anchor='mm')
            elif style=='envelope':
                d.text((x,y+8),p['name'].split()[-1].upper(),font=font(19),fill=MUTED)
                paste(im,'fader-190.png',x+4,y+42,norm(p),40)
                d.text((x+w/2,y+98),value(p),font=font(22),fill=WHITE,anchor='mm')
            elif p['kind']=='bool':
                d.text((x+10,y+10),p['name'],font=font(20),fill=MUTED)
                paste(im,'toggle-on.png' if p['default'] else 'toggle-off.png',x+10,y+52)
            elif (p['unit']=='%' and not p['id'].startswith(('amplitude','ti2Amplitude','filterEnvelope','modEnvelope'))) or p['id'].startswith('arpStep'):
                d.text((x+10,y+4),p['name'],font=font(20),fill=MUTED)
                paste(im,'fader-268.png',x+10,y+38,norm(p),40)
                d.text((x+w-10,y+82),value(p),font=font(24),fill=WHITE,anchor='ra')
            else:
                paste(im,f'knob-80-{"bi" if p["min"]<0 else "uni"}.png',x+4,y+22,norm(p))
                words=p['name'].split();lines=['']
                for word in words:
                    test=(lines[-1]+' '+word).strip()
                    if d.textlength(test,font=font(19))>w-108 and lines[-1]:lines.append(word)
                    else:lines[-1]=test
                d.multiline_text((x+94,y+8),'\n'.join(lines[:2]),font=font(19),fill=MUTED,spacing=1)
                d.text((x+94,y+66),value(p),font=font(25),fill=WHITE)
        if page['kind']=='oscillators':
            for osc in range(3):
                x=24+420*osc;d.text((x+8,98),f'OSC {osc+1}   >',font=font(19),fill=WHITE)
                mode=params[byid[f'oscillator{osc+1}']];d.text((x+112,98),value(mode),font=font(20),fill=WHITE)
                for point in range(96):paste(im,'wave-point.png',x+4+point*4,142,params[byid[f'visual.wave.{osc}.{point}']]['default'],112,128)
        if page['kind']=='filterpanels':
            for f in range(2):
                x=24+628*f;d.text((x+14,98),f'FILTER {f+1}  >',font=font(21),fill=WHITE);d.text((x+200,98),value(params[byid[f'filter{f+1}Mode']]),font=font(21),fill=WHITE)
                for point in range(96):paste(im,'filter-red.png' if f==0 else 'filter-grey.png',x+14+point*6,144,params[byid[f'visual.filter.{f}.{point}']]['default'],156,128)
                cutoff=params[byid['cutoff2Hz' if f else 'cutoffHz']];reso=params[byid['resonance2Q' if f else 'resonanceQ']]
                paste(im,f'puck-{"grey" if f else "red"}.png',x+14+round(norm(cutoff)*552),144+round((1-norm(reso))*132))
        if page['kind']=='filtergraph':
            for f in range(2):
                paste(im,'graph-select-on.png' if f==0 else 'graph-select-off.png',980+140*f,82)
                d.text((1044+140*f,106),f'EDIT F{f+1}',font=font(19),fill=WHITE,anchor='mm')
                for point in range(192):paste(im,'filter-red.png' if f==0 else 'filter-grey.png',64+point*6,144,params[byid[f'visual.filter.{f}.{point}']]['default'],156,128)
            cutoff=params[byid['cutoffHz']];reso=params[byid['resonanceQ']]
            paste(im,'puck-red.png',64+round(norm(cutoff)*(1152-24)),144+round((1-norm(reso))*(156-24)))
        # Native Envelope widget preview uses its four bound defaults.
        if page['kind']=='envelopepanels':
            for row in range(4):
                x=38+628*(row%2);y=124+248*(row//2);stages=[params[i] for i in page['params'][row*4:row*4+4]]
                sustain=norm(stages[2]);points=[(x+8,y+86),(x+60+int(norm(stages[0])*70),y+8),(x+250,y+85-int(sustain*75)),(x+440,y+85-int(sustain*75)),(x+568,y+86)]
                d.polygon(points+[(x+568,y+88),(x+8,y+88)],fill='#45202b');d.line(points,fill=RED,width=2)
                for xx,yy in points[1:-1]:d.ellipse((xx-5,yy-5,xx+5,yy+5),fill=RED,outline=WHITE)
        if page['kind']=='envelopes':
            for row,title in enumerate(['AMP','FILTER','MOD 1','MOD 2']):
                y=90+124*row;stages=[params[i] for i in page['params'][row*4:row*4+4]]
                d.text((40,y+8),title,font=font(17,True),fill=WHITE)
                sustain=norm(stages[2]);points=[(42,y+103),(84+int(norm(stages[0])*35),y+37),(190,y+102-int(sustain*65)),(302,y+102-int(sustain*65)),(374,y+103)]
                d.polygon(points+[(374,y+104),(42,y+104)],fill='#45202b');d.line(points,fill=RED,width=2)
                for x,yy in points[1:-1]:d.ellipse((x-4,yy-4,x+4,yy+4),fill=RED,outline=WHITE)
        mpc_extra_panels.render(SimpleNamespace(page=page,draw=d,params=params,byid=byid,paste=paste,image=im,font=font,norm=norm,value=value,actual=actual))
        d.text((924,21),'MASTER',font=font(16),fill=MUTED);paste(im,'fader-190.png',1000,22,norm(params[0]),40)
        d.text((1254,25),value(params[0]),font=font(20),fill=WHITE,anchor='ra')
        d.text((635,606),'READY',font=font(18),fill=WHITE,anchor='mm')
        content=im.convert('RGB');content.save(out/f'{n:02d}-{page["section"].lower()}-content.png')
        if page['section']=='SHAPE':
            content_draw=ImageDraw.Draw(content)
            content_draw.rectangle((740,12,900,60),fill='#1e1f22')
            if page.get('is_more') or page['title'] in ('DUAL FILTERS','FOUR ENVELOPES'):
                content_draw.text((819,36),'<  BACK' if page.get('is_more') else 'MORE  >',font=font(21),fill=WHITE,anchor='mm')
            content_draw.rectangle((890,599,1279,627),fill=BG)
            content_draw.text((1256,610),'FILTER / ENV / LFO  ·  '+str(page['subtab']+1)+'/3',font=font(14),fill=MUTED,anchor='rm')
        screen=Image.new('RGB',(1280,800),'#111214');screen.paste(content,(0,110));hd=ImageDraw.Draw(screen)
        hd.text((26,22),'PLUGIN PROGRAM  /  VIRION',font=font(22,True),fill=WHITE)
        hd.rounded_rectangle((390,16,900,58),radius=5,fill='#26282d',outline=EDGE)
        hd.text((645,37),'‹     '+actual.get('program','EDM')+'     ›',font=font(22),fill=WHITE,anchor='mm')
        hd.text((1250,30),'120.00 BPM',font=font(20),fill=MUTED,anchor='ra')
        hd.text((26,78),'HOST FRAME SHOWN FOR SCALE — VERIFY ON MPC XL',font=font(14),fill=MUTED)
        for i,section in enumerate(sections):
            left=round(i*1280/len(sections));right=round((i+1)*1280/len(sections))-2
            hd.rectangle((left,742,right,798),fill='#a21931' if section==page['section'] else '#26282d')
            hd.text(((left+right)/2,770),'FLT/ENV/LFO' if section=='SHAPE' else section,font=font(20,True),fill=WHITE,anchor='mm')
        screen.save(out/f'{n:02d}-{page["section"].lower()}-screen.png')
    cards='\n'.join(f'<button data-group="{p["section"]}" onclick="show({n})">{html.escape(p["title"])}</button>' for n,p in enumerate(pages))
    names=json.dumps([f'{n:02d}-{p["section"].lower()}-screen.png' for n,p in enumerate(pages)])
    (out/'index.html').write_text(f'''<!doctype html><meta charset="utf-8"><title>Virion MPC skin previews</title>
<style>body{{background:#111214;color:#eee;font:16px system-ui;margin:20px}}button{{background:#26282d;color:#eee;border:1px solid #555;padding:12px;margin:3px;cursor:pointer}}button.active{{background:#a21931}}img{{width:100%;max-width:1280px;display:block;margin:20px auto}}nav{{max-width:1280px;margin:auto}}p{{max-width:1280px;margin:12px auto}}</style>
<p>Actual skin content: 1280 × 628. Full-screen previews: 1280 × 800 with illustrative host framing. All controls are bound to the native engine. Sampled modes need user libraries.</p><nav>{cards}</nav><img id="screen" alt="Virion skin page"><script>const files={names};function show(n){{document.getElementById('screen').src=files[n];document.querySelectorAll('button').forEach((b,i)=>b.classList.toggle('active',i===n));}}show(0);</script>''')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--sdk',type=Path,required=True)
    build(parser.parse_args().sdk.resolve())
