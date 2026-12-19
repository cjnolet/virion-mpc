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
    if p['kind']=='choice':return p['choices'][round(p['default'])]
    if p['kind']=='bool':return 'ON' if p['default'] else 'OFF'
    number=p['default']
    text=f'{number:.2f}'.rstrip('0').rstrip('.') if number!=int(number) else str(int(number))
    return text+(' '+p['unit'] if p['unit'] else '')


def build_pages(parameters):
    table={p['id']:i for i,p in enumerate(parameters)}
    used={i for i,p in enumerate(parameters) if p.get('readonly')};pages=[]
    def page(section,title,keys,kind='grid'):
        indices=[table[k] if k is not None else None for k in keys]
        used.update(i for i in indices if i is not None)
        pages.append(dict(section=section,title=title,params=indices,kind=kind))
    page('MAIN','PERFORMANCE MACROS',[f'macro.{k}' for k in ['brightness','resonance','movement','character','attack','release','space','width']],'macros')
    used.add(table['gain']) # real master control is repeated in each page header
    page('OSC','OSCILLATORS',[
        'oscillator1','oscillator1Semitones','pulseWidth','oscillatorMix',
        'oscillator2','oscillator2Semitones','detuneCents','pulseWidth2',
        'oscillator3','oscillator3Semitones','oscillator3DetuneCents','oscillator3Level',
        'unison','unisonDetuneCents','subLevel','noiseLevel'])
    other=[p['id'] for i,p in enumerate(parameters) if i not in used and
           not p['id'].startswith(('ti2Amplitude','amplitude','filter','mod','lfo','arp','effects','cutoff','resonance','keyTracking','velocityToCutoff','pan'))]
    for start in range(0,len(other),16):page('OSC',f'OSC DETAIL {start//16+1}',other[start:start+16])
    page('FILTER','DUAL FILTERS',[
        'cutoffHz','resonanceQ','cutoff2Hz','resonance2Q',
        'filter1Mode','filter2Mode','filterRouting','filterBalance',
        'filterEnvelopeOctaves','keyTracking','velocityToCutoff','pan'])
    page('ENV','FOUR ENVELOPES',[prefix+'.'+stage for prefix in ['amplitude','filterEnvelope','modEnvelope0','modEnvelope1'] for stage in ['attack','decay','sustain','release']],'envelopes')
    page('ENV','AMPLITUDE DETAIL',['amplitudeVelocityAmount','ti2Amplitude',None,None]+[f'ti2Amplitude{i}' for i in range(5)])
    page('LFO','LOW FREQUENCY OSCILLATORS',[f'lfo{i}.{s}' for i in range(2) for s in ['waveform','rateHz','tempoSync','beatsPerCycle']])
    for start in range(0,32,4):
        page('MOD',f'MODULATION {start+1:02d} - {start+4:02d}',[f'mod{i}.{s}' if s else None for i in range(start,start+4) for s in ['source','destination','amount',None]],'routes')
    page('FX','STEREO EFFECTS',[
        'effects.drive','effects.distortionMix',None,None,
        'effects.chorusRateHz','effects.chorusDepthMs','effects.chorusMix',None,
        'effects.delaySeconds','effects.delayFeedback','effects.delayMix','effects.delaySync',
        'effects.delayBeats','effects.reverbSize','effects.reverbDamping','effects.reverbMix'])
    page('ARP','ARPEGGIATOR',[
        'arpeggiator.mode','arpeggiator.clock','arpeggiator.octaves','arpeggiator.hold',
        'arpeggiator.noteLength','arpeggiator.swing','arpeggiator.userLength','arpeggiator.pattern',
        'arpeggiator.tempoSync','arpeggiator.tempo'])
    for start in range(0,32,4):
        page('STEPS',f'ARP STEPS {start+1:02d} - {start+4:02d}',[f'arpStep{i}.{s}' if s else None for i in range(start,start+4) for s in ['length','velocity','enabled',None]],'steps')
    missing=set(range(len(parameters)))-used
    if missing:raise ValueError('Unplaced parameters: '+str([parameters[i]['id'] for i in missing]))
    assert len(pages)<=32
    return pages


def make_assets(out):
    for size in (80,132):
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
    for width in (268,190):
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


def build(sdk):
    sys.path.insert(0,str(sdk/'tools'));import gen_ui as ui
    params=json.loads((PROJECT/'parameters.json').read_text());pages=build_pages(params)
    out=PROJECT/'skins';out.mkdir(exist_ok=True)
    previews=PROJECT/'build/previews';previews.mkdir(parents=True,exist_ok=True)
    make_assets(out)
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
            if style=='macro':
                children=[label('name',title.upper(),f'0 0 {w} 32',24,'fff4f3ef',align='horizontallyCentred verticallyCentred'),
                    ui.entry('dial','Knob',ui.knob_filmstrip_data('knob-132-uni.png',127),f'{(w-132)//2} 38 132 132','No','Show','Always'),
                    label('value',None,f'0 172 {w} 34',27,'fff4f3ef','Value',align='horizontallyCentred verticallyCentred',unit=p['unit'])]
            elif style=='envelope':
                children=[label('name',title.split()[-1].upper(),f'0 6 {w} 28',19),
                    ui.entry('fader','Knob',ui.knob_filmstrip_data('fader-190.png',127,'Horizontal'),'4 42 190 40','No','Show','Always'),
                    label('value',None,f'0 84 {w} 28',22,'fff4f3ef','Value',align='horizontallyCentred verticallyCentred',unit=p['unit'])]
            elif p['kind']=='bool':
                children=[label('name',title,f'10 2 {w-20} 40',20),
                    ui.entry('toggle','Button',ui.button_data('toggle-on.png','toggle-off.png',1,1),'10 52 268 48','Yes','Show','Always')]
            elif p['unit']=='%' or p['id'].endswith(('.attack','.decay','.sustain','.release')) or p['id'].startswith('arpStep'):
                children=[label('name',title,f'10 0 {w-20} 32',20),
                    ui.entry('fader','Knob',ui.knob_filmstrip_data('fader-268.png',127,'Horizontal'),'10 38 268 40','No','Show','Always'),
                    label('value',None,f'10 80 {w-20} 30',24,'fff4f3ef','Value',align='right',unit=p['unit'])]
            else:
                children=[ui.entry('dial','Knob',ui.knob_filmstrip_data(f'knob-80-{"bi" if bipolar else "uni"}.png',127),'4 22 80 80','No','Show','Always'),
                    label('name',title,f'94 8 {w-104} 48',19),
                    label('value',None,f'94 64 {w-104} 36',25,'fff4f3ef','Value',unit=p['unit'])]
            focus=ui.entry('focus','Focus',ui.focus_data('ffed2443'),f'0 0 {w} {h}','No','Show','WhenFocussed')
            define(key,[focus]+children,ui.control_actions(overlay))
        return ui.entry(p['name'],key,ui.obj(('version',1),('handleName','Data')),f'{x} {y} {w} {h}','Yes','Hide','Always',remap=[('Data',f'Parameter {index}')])
    defined=set()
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
            for n,index in enumerate(page['params']):
                row,col=divmod(n,4);x=24+310*col;y=98+246*row
                d.rounded_rectangle((x-4,y-8,x+292,y+222),radius=9,fill=PANEL,outline=EDGE)
                children.append(control(index,x,y,288,216,'macro'));slots.append(dict(index=index,x=x,y=y,w=288,h=216,style='macro'))
                mapping[f'Q-Link {13+col-row*4}']=index
            rects=['16 90 1234 232','16 336 1234 232']
        elif page['kind']=='envelopes':
            for row,title in enumerate(['AMP','FILTER','MOD 1','MOD 2']):
                y=90+124*row
                d.rounded_rectangle((24,y,394,y+116),radius=8,fill=PANEL,outline=EDGE)
                env=ui.obj(('version',1),('envelopeType','ADSR'),('envelopeStyle','WithHeader'),('envelopeName',title),
                    ('backgroundColour','ff212225'),('scaleColour','ff393b40'),('lineColour','ffed2443'),('fillColour','35ed2443'),
                    ('highlightColour','ffffffff'),('lineWidth',2),('handleWidth',24),('handleHeight',24),('handleShape','Circle'),
                    ('handleLineWidth',2),('handleLineColour','ffffffff'),('handleFillColour','ff212225'),('handleTextColour','ffffffff'),
                    ('handleLineWidthOnPressed',2),('handleLineColourOnPressed','ffffffff'),('handleFillColourOnPressed','ffed2443'),
                    ('handleTextColourOnPressed','ffffffff'),('handleArrowLineColourOnPressed','ffffffff'),('handleArrowFillColourOnPressed','ffed2443'))
                for stage,index in zip(['attack','decay','sustain','release'],page['params'][row*4:row*4+4]):env.append((stage+'Handle',f'Parameter {index}'))
                for stage in ['attack','decay','release']:env.append((stage+'ShapeHandle','Invalid'))
                env.extend([('forceHideShapeHandles',True),('forceCurveShape',.5),('curveType','Quadratic')])
                children.append(ui.entry(title+' envelope','Envelope',env,f'26 {y+2} 366 112','No','Show','Always'))
                for col,index in enumerate(page['params'][row*4:row*4+4]):
                    x=420+210*col
                    children.append(control(index,x,y,200,116,'envelope'));slots.append(dict(index=index,x=x,y=y,w=200,h=116,style='envelope'))
                    mapping[f'Q-Link {13+col-row*4}']=index
                rects.append(f'412 {y-2} 844 120')
        else:
            for n,index in enumerate(page['params']):
                row,col=divmod(n,4);x=24+310*col;y=94+122*row
                if index is None:
                    if page['kind'] in ('routes','steps'):
                        d.text((x+144,y+50),('ROUTE ' if page['kind']=='routes' else 'STEP ')+f'{sub*4+row+1:02d}',font=font(25,True),fill=MUTED,anchor='mm')
                    continue
                d.rounded_rectangle((x-3,y-3,x+291,y+113),radius=8,fill=PANEL,outline=EDGE)
                children.append(control(index,x,y,288,110));slots.append(dict(index=index,x=x,y=y,w=288,h=110,style='normal'))
                mapping[f'Q-Link {13+col-row*4}']=index
            for row in range(math.ceil(len(page['params'])/4)):
                columns=[n%4 for n,index in enumerate(page['params']) if n//4==row and index is not None]
                if columns:rects.append(f'{16+310*min(columns)} {86+122*row} {304+310*(max(columns)-min(columns))} 126')
        # One master touch box and all page controls fit inside the 1280 x 628 host area.
        for slot in slots:
            assert slot['x']>=0 and slot['y']>=0 and slot['x']+slot['w']<=1280 and slot['y']+slot['h']<=628
        bg=f'page-{pi:02d}.png';surface.save(out/bg)
        root=ui.component_definition([],children,'ff141517',bg_image=bg)
        tabs.append(ui.obj(('version',1),('tabName',section if sub==0 else f'{section} {sub+1}'),('fnKeyIndex',section_names.index(section)),('fnKeySubIndex',sub),('componentDefinition',root),('qlinkBoundsData',rects)))
        qlinks.append(ui.obj(('Tab',section_names.index(section)+1),('SubTab',sub+1),('Bank Direction','RowTopDown'),('Q-Links',ui.Obj(list(mapping.items())))))
        layout.append(dict(**page,slots=slots,background=bg,function_key=section_names.index(section),subtab=sub,qlink_rects=rects))
    replacements=[ui.obj(('key',f'Parameter {i}'),('value',p['choices'] if p['kind']=='choice' else ['Off','On'])) for i,p in enumerate(params) if p['kind'] in ('choice','bool')]
    tui=ui.obj(('pageData',ui.obj(('version',1),('componentDefinitions',ui.obj(('version',2),('importFiles',[]),('localComponentDefinitions',definitions))),
        ('replacementStrings',replacements),('info',ui.obj(('version',1),('type','CompleteDescription'))),('tabs',tabs))))
    program={f'Q-Link {n}':n if n<=8 else 0 if n==9 else -1 for n in range(1,17)}
    q=ui.obj(('version',4),('info',ui.obj(('version',1),('type','CompleteDescription'))),('Screen Mode Q-Links',ui.obj(('version',4),('map',qlinks))),('Program Mode Q-Links',ui.Obj(list(program.items()))))
    (out/'TUI.json').write_text(ui.dump_json(tui)+'\n');(out/'Q-Links.json').write_text(ui.dump_json(q)+'\n')
    (PROJECT/'skin-layout.json').write_text(json.dumps(layout,indent=2)+'\n')
    render_previews(out,previews,layout,params,section_names)
    print(f'Built {len(pages)} pages, {len(section_names)} sections, {len(params)} bound parameters at 1280 x 628.')


def render_previews(skins,out,pages,params,sections):
    assets={}
    for p in skins.glob('*.png'):
        if not p.name.startswith('page-'):assets[p.name]=Image.open(p).convert('RGBA')
    def paste(im,name,x,y,pos=None,fh=None):
        asset=assets[name]
        if pos is not None:
            fh=fh or asset.width;frame=min(126,max(0,round(pos*126)));asset=asset.crop((0,frame*fh,asset.width,(frame+1)*fh))
        im.paste(asset,(x,y),asset)
    for n,page in enumerate(pages):
        im=Image.open(skins/page['background']).convert('RGBA');d=ImageDraw.Draw(im)
        for slot in page['slots']:
            p=params[slot['index']];x=slot['x'];y=slot['y'];w=slot['w'];style=slot['style']
            if style=='macro':
                d.text((x+w/2,y+14),p['name'].upper(),font=font(24,True),fill=WHITE,anchor='mm')
                paste(im,'knob-132-uni.png',x+(w-132)//2,y+38,norm(p))
                d.text((x+w/2,y+188),value(p),font=font(27),fill=WHITE,anchor='mm')
            elif style=='envelope':
                d.text((x,y+8),p['name'].split()[-1].upper(),font=font(19),fill=MUTED)
                paste(im,'fader-190.png',x+4,y+42,norm(p),40)
                d.text((x+w/2,y+98),value(p),font=font(22),fill=WHITE,anchor='mm')
            elif p['kind']=='bool':
                d.text((x+10,y+10),p['name'],font=font(20),fill=MUTED)
                paste(im,'toggle-on.png' if p['default'] else 'toggle-off.png',x+10,y+52)
            elif p['unit']=='%' or p['id'].endswith(('.attack','.decay','.sustain','.release')) or p['id'].startswith('arpStep'):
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
        # Native Envelope widget preview uses its four bound defaults.
        if page['kind']=='envelopes':
            for row,title in enumerate(['AMP','FILTER','MOD 1','MOD 2']):
                y=90+124*row;stages=[params[i] for i in page['params'][row*4:row*4+4]]
                d.text((40,y+8),title,font=font(17,True),fill=WHITE)
                sustain=norm(stages[2]);points=[(42,y+103),(84+int(norm(stages[0])*35),y+37),(190,y+102-int(sustain*65)),(302,y+102-int(sustain*65)),(374,y+103)]
                d.polygon(points+[(374,y+104),(42,y+104)],fill='#45202b');d.line(points,fill=RED,width=2)
                for x,yy in points[1:-1]:d.ellipse((x-4,yy-4,x+4,yy+4),fill=RED,outline=WHITE)
        d.text((924,21),'MASTER',font=font(16),fill=MUTED);paste(im,'fader-190.png',1000,22,norm(params[0]),40)
        d.text((1254,25),value(params[0]),font=font(20),fill=WHITE,anchor='ra')
        d.text((635,606),'READY',font=font(18),fill=WHITE,anchor='mm')
        content=im.convert('RGB');content.save(out/f'{n:02d}-{page["section"].lower()}-content.png')
        screen=Image.new('RGB',(1280,800),'#111214');screen.paste(content,(0,110));hd=ImageDraw.Draw(screen)
        hd.text((26,22),'PLUGIN PROGRAM  /  VIRION',font=font(22,True),fill=WHITE)
        hd.rounded_rectangle((390,16,900,58),radius=5,fill='#26282d',outline=EDGE)
        hd.text((645,37),'‹     INIT     ›',font=font(22),fill=WHITE,anchor='mm')
        hd.text((1250,30),'120.00 BPM',font=font(20),fill=MUTED,anchor='ra')
        hd.text((26,78),'HOST FRAME SHOWN FOR SCALE — VERIFY ON MPC XL',font=font(14),fill=MUTED)
        for i,section in enumerate(sections):
            left=round(i*1280/len(sections));right=round((i+1)*1280/len(sections))-2
            hd.rectangle((left,742,right,798),fill='#a21931' if section==page['section'] else '#26282d')
            hd.text(((left+right)/2,770),section,font=font(20,True),fill=WHITE,anchor='mm')
        screen.save(out/f'{n:02d}-{page["section"].lower()}-screen.png')
    cards='\n'.join(f'<button data-group="{p["section"]}" onclick="show({n})">{html.escape(p["title"])}</button>' for n,p in enumerate(pages))
    names=json.dumps([f'{n:02d}-{p["section"].lower()}-screen.png' for n,p in enumerate(pages)])
    (out/'index.html').write_text(f'''<!doctype html><meta charset="utf-8"><title>Virion MPC skin previews</title>
<style>body{{background:#111214;color:#eee;font:16px system-ui;margin:20px}}button{{background:#26282d;color:#eee;border:1px solid #555;padding:12px;margin:3px;cursor:pointer}}button.active{{background:#a21931}}img{{width:100%;max-width:1280px;display:block;margin:20px auto}}nav{{max-width:1280px;margin:auto}}p{{max-width:1280px;margin:12px auto}}</style>
<p>Actual skin content: 1280 × 628. Full-screen previews: 1280 × 800 with illustrative host framing. All controls are bound to the native engine. Sampled modes need user libraries.</p><nav>{cards}</nav><img id="screen" alt="Virion skin page"><script>const files={names};function show(n){{document.getElementById('screen').src=files[n];document.querySelectorAll('button').forEach((b,i)=>b.classList.toggle('active',i===n));}}show(0);</script>''')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--sdk',type=Path,required=True)
    build(parser.parse_args().sdk.resolve())
