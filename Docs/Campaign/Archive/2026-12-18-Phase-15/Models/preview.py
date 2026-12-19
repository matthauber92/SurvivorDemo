"""Orthographic mesh inspection with a depth buffer."""
import math,struct,zlib,vehicles as car
from pathlib import Path
def chunk(tag,b):
    return struct.pack('>I',len(b))+tag+b+struct.pack('>I',zlib.crc32(tag+b))
def draw():
    w,h=970,540
    pixels=bytearray([212,218,211])*(w*h)
    depth=[-1.e7]*(w*h)
    for i in range(4):
        m=car.vehicle(i<2)
        pts=[]
        for x,y,z in m['p']:
            a,b,c=car.rotate(car.rotate((x,y,z),yaw=.82+(i%2)*math.pi),roll=.34)
            pts.append((w*(.25+.5*(i%2))+a*86,h*(.25+.5*(i//2))+(1.-c)*86,-b))
        for tri in m['f']:
            a,b,c=(pts[t] for t in tri)
            ax,ay,az=a;bx,by,bz=b;cx,cy,cz=c
            det=(bx-ax)*(cy-ay)-(by-ay)*(cx-ax)
            if abs(det)<.001:continue
            dx=((bz-az)*(cy-ay)-(cz-az)*(by-ay))/det
            dy=((cz-az)*(bx-ax)-(bz-az)*(cx-ax))/det
            lit=.58+max(0,min(1,(.3+dy*.85+dx*.36)/math.sqrt(1+dx*dx+dy*dy)))
            col=bytes([min(255,round(255*(sum(m['c'][t][i] for t in tri)/3*lit)**.45))for i in range(3)])
            for y in range(max(0,int(min(ay,by,cy))),min(h,1+int(max(ay,by,cy)))):
                for x in range(max(0,int(min(ax,bx,cx))),min(w,1+int(max(ax,bx,cx)))):
                    u=((x-ax)*(cy-ay)-(y-ay)*(cx-ax))/det
                    v=((bx-ax)*(y-ay)-(by-ay)*(x-ax))/det
                    if u<0 or v<0 or u+v>1:continue
                    j=y*w+x;d=az+dx*(x-ax)+dy*(y-ay)
                    if d>depth[j]:
                        depth[j]=d;pixels[j*3:j*3+3]=col
    png=b'\x89PNG\r\n\x1a\n'+chunk(b'IHDR',struct.pack('>IIBBBBB',w,h,8,2,0,0,0))
    raw=b''.join(b'\0'+pixels[y*w*3:(y+1)*w*3] for y in range(h))
    png+=chunk(b'IDAT',zlib.compress(raw))+chunk(b'IEND',b'')
    Path(__file__).with_name('Preview.png').write_bytes(png)
if __name__=='__main__':draw()
