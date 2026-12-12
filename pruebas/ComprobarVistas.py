"""Compara la vista previa PureBasic con el primer fotograma real RGB565."""
from pathlib import Path
from PIL import Image
import sys
fondos, fotogramas = map(Path, sys.argv[1:3])
def rgb565(im):
    return [((r>>3)<<11)|((g>>2)<<5)|(b>>3) for r,g,b in im.convert('RGB').getdata()]
for tipo in ('F','O'):
    vista=Image.open(fondos/(tipo+'_vista.bmp'))
    referencia=Image.open(fotogramas/(tipo+'_0.ppm')).resize((480,180), Image.Resampling.NEAREST)
    assert vista.size == referencia.size
    a,b=rgb565(vista),rgb565(referencia)
    diferentes=sum(x!=y for x,y in zip(a,b))
    print(f'OK {tipo}: {len(a)} pixeles de vista previa, distintos RGB565={diferentes}.')
    assert diferentes==0
