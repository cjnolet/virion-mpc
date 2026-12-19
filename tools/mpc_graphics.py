"""Shared parameter layout and connected-line artwork for native MPC graphs."""
from PIL import Image, ImageDraw

LEVELS=64
FRAMES=LEVELS*LEVELS
PRIMARY_COUNT=7*96
TABLE_LAYERS=5
TABLE_REAR_SEGMENTS=32
TABLE_FRONT_SEGMENTS=64
TABLE_COUNT=3*(TABLE_LAYERS*TABLE_REAR_SEGMENTS+TABLE_FRONT_SEGMENTS)
VALUE_COUNT=PRIMARY_COUNT+TABLE_COUNT


def key(bank,kind,channel,point,layer=None):
    if kind=='table':return f'visual.table.{bank}.{channel}.{layer}.{point}'
    return f'visual.{kind}.{channel}.{point}' if bank==0 else f'visual.segment.1.{kind}.{channel}.{point}'


def bank_keys(bank):
    keys=[key(bank,kind,channel,point) for kind,channels in [('wave',3),('filter',2),('lfo',2)] for channel in range(channels) for point in range(96)]
    keys += [key(bank,'table',channel,point,layer) for channel in range(3) for layer in range(TABLE_LAYERS+1) for point in range(TABLE_FRONT_SEGMENTS if layer==TABLE_LAYERS else TABLE_REAR_SEGMENTS)]
    assert len(keys)==VALUE_COUNT
    return keys


def make_atlas(path,step,height,colour):
    # One-pixel overlaps connect adjacent strips even at a
    # near-vertical slope. Both endpoints are encoded in a single frame index.
    scale=4;width=step+2
    strip=Image.new('RGBA',(width,height*FRAMES))
    for start in range(LEVELS):
        for end in range(LEVELS):
            tile=Image.new('RGBA',(width*scale,height*scale));d=ImageDraw.Draw(tile)
            y0=(2+(1-start/(LEVELS-1))*(height-5))*scale
            y1=(2+(1-end/(LEVELS-1))*(height-5))*scale
            points=[(scale,y0),((step+1)*scale,y1)]
            d.line(points,fill=colour,width=round(2.5*scale))
            tile=tile.resize((width,height),Image.Resampling.LANCZOS)
            strip.paste(tile,(0,(start*LEVELS+end)*height))
    strip.save(path)


def make_assets(out):
    for name,step,height,colour in [
        ('wave-line.png',4,112,'#ff304a'),('wave-wide.png',6,160,'#ff304a'),
        ('table-selected-wide.png',8,44,'#ff304a'),('filter-line-red.png',6,236,'#ff304a'),
        ('filter-line-grey.png',6,236,'#d5d8dc'),('lfo-line.png',6,192,'#ff304a'),
        ('table-line-grey.png',8,112,'#727c85'),('table-line-red.png',4,112,'#ff304a')]:
        make_atlas(out/name,step,height,colour)
