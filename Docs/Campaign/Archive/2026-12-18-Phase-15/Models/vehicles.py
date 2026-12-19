"""Original coastal service pickup and evacuation wagon. Metres, +X forward, +Y right, +Z up.
UE winding, vertex colour is linear RGB. Local rigid transforms only, no imported assets.
"""
from pathlib import Path
import math,json,random,collections
from math import sin,cos,pi
def ink(h):return tuple(((int(h[k:k+2],16)/255+.055)/1.055)**2.4 for k in (0,2,4))
rubber,black,metal,light,frame,glass,cream,wood,rust,amber,red,lamp=[ink(v) for v in
 ('292929','1e2422','656960','9b9c8f','353936','203039','c2bca3','6d5240','77462f','bb6926','983428','d8c79c')]
def tint(c,s):return tuple(round(max(.002,min(1.,v*s)),5)for v in c)
def add(a,b):return tuple(x+y for x,y in zip(a,b))
def mul(a,s):return tuple(x*s for x in a)
def rotate(p,yaw=0,pitch=0,roll=0):
    x,y,z=p
    y,z=y*cos(roll)-z*sin(roll),y*sin(roll)+z*cos(roll)
    x,z=x*cos(pitch)-z*sin(pitch),x*sin(pitch)+z*cos(pitch)
    return (x*cos(yaw)-y*sin(yaw),x*sin(yaw)+y*cos(yaw),z)
def begin(seed):
    global M,r
    r=random.Random(seed)
    M=dict(p=[],f=[],c=[])
def solid(layers,c,at=(0,0,0),rot=(),grain=0):
    """CCW loops viewed from upper end."""
    n=len(layers[0]);base=len(M['p'])
    for i,ring in enumerate(layers):
        assert len(ring)==n
        for j,v in enumerate(ring):
            p=add(at,rotate(v,*rot))
            M['p'].append([round(a,5) for a in p])
            M['c'].append([*tint(c,r.uniform(1-grain,1+grain)),1])
    def face(*ii):
        for j in range(1,len(ii)-1):M['f'].append([base+ii[0],base+ii[j],base+ii[j+1]])
    face(*range(n))
    for i in range(len(layers)-1):
        for j in range(n):
            a=i*n+j;b=i*n+(j+1)%n
            face(a,a+n,b+n,b)
    face(*reversed(range(n*(len(layers)-1),n*len(layers))))
def rect(a,b,w,z,k=0):
    if k:return [(a+k,-w,z),(b-k,-w,z),(b,-w+k,z),(b,w-k,z),(b-k,w,z),(a+k,w,z),(a,w-k,z),(a,-w+k,z)]
    return [(a,-w,z),(b,-w,z),(b,w,z),(a,w,z)]
def box(p,d,c,rot=(),g=.06):
    a,b,h=[n*.5 for n in d]
    solid([rect(-a,a,b,-h),rect(-a,a,b,h)],c,p,rot,g)
def rail(a,b,w,c,h=None):
    x,y,z=[j-i for i,j in zip(a,b)]
    box(mul(add(a,b),.5),(math.dist(a,b),w,h or w),c,(math.atan2(y,x),math.atan2(z,math.hypot(x,y))))
def spin(loc,profile,c,rot=(),sides=16,grain=.12):
    solid([[(rad*cos(i*2*pi/sides),rad*sin(i*2*pi/sides),z)for i in range(sides)]for z,rad in profile],c,loc,rot,grain)
def wheel(x,s,rad,width,off,flat=False):
    y=s*off
    h=rad*(.83 if flat else 1)
    start=len(M['p'])
    spin((x,y,h),[(-width*.5,rad*.80),(-width*.39,rad),(width*.39,rad),(width*.5,rad*.80)],rubber,(0,0,-s*pi/2),20)
    if flat:
        for v in M['p'][start:]:
            if v[2]<.055:v[1]+=s*.016;v[2]=max(0,v[2])
    for d,diam,c in [(0,.57,metal),(.016,.44,frame),(.029,.32,rust if flat else light),(.044,.19,metal)]:
        spin((x,y+s*(width*.5+d),h),[(-.008,rad*diam),(.011,rad*diam)],c,(0,0,-s*pi/2),12)
    for n in range(5):
        a=n*2*pi/5
        box((x+rad*.248*cos(a),y+s*(width*.5+.042),h+rad*.248*sin(a)),(.021,.013,.021),black)
def vehicle(pickup):
    begin(151 if pickup else 427)
    paint=ink('536253'if pickup else '6f4440')
    belt=ink('b29d73'if pickup else '937c66')
    half=2.49 if pickup else 2.30
    w=.965 if pickup else .893
    R=.393 if pickup else .328
    height=1.18 if pickup else .99
    roof=1.897 if pickup else 1.565
    bottom=.409 if pickup else .317
    deck=2*R+.077
    axles=(-1.52,1.47)if pickup else(-1.36,1.32)
    cab=-.47 if pickup else -2.205
    front=1.09 if pickup else 1.017
    box((-.04,0,bottom+.025),(half*2-.26,1.12,.29),frame)
    for x in axles:
        box((x,0,R),( .17,1.57,.13),black)
        for s in [-1,1]:wheel(x,s,R,.264 if pickup else .225,w-.112,flat=x<0 and s<0)
    # Three side panels terminate at the sloping arch openings.
    a,b=axles
    for i,(x0,x1) in enumerate([(-half,a-R-.055),(a+R+.055,b-R-.055),(b+R+.055,half)]):
        aa=x0+(.06 if not i else -.077)
        bb=x1-(.06 if i==2 else -.077)
        solid([rect(aa,bb,w-.043,bottom,.042),rect(x0,x1,w,bottom+.19,.05),rect(x0,x1,w,deck,.05)],paint,grain=.31)
    solid([rect(-half,half,w,deck,.065),rect(-half,half,w,height-.065,.065),rect(-half+.049,half-.06,w-.045,height,.08)],paint,grain=.20)
    for s in (-1,1):
        for x in axles:
            yy=s*(w+.012)
            points=[(x+t*R,yy,bottom+v*(deck-bottom))for t,v in [(-1.18,.04),(-1.18,.46),(-.78,1),(.78,1),(1.18,.46),(1.18,.04)]]
            for p,q in zip(points,points[1:]):rail(p,q,.052,metal,.063)
        box((0,s*(w+.004),deck+.045),(half*2-.2,.021,.05),belt)
        box((0,s*(w-.029),bottom+.024),(axles[1]-axles[0]-R*2-.12,.069,.074),frame)
        for xx in ([-.43,.942] if pickup else [-1.02,-.155,.857]):
            box((xx,s*(w+.003),(bottom+height)/2),(.012,.016,height-bottom-.094),frame)
        for xx in ([-.255]if pickup else[-.83,.01]):
            box((xx,s*(w+.02),height-.123),(.146,.039,.034),metal)
        rail((.82,s*w,height),(.78,s*(w+.158),height+.149),.024,frame)
        box((.78,s*(w+.168),height+.145),(.088,.118,.145),metal)
        # Small rust remnants around the lower seams.
        for j in range(9):
            x=r.uniform(-.88,.88)
            box((x,s*(w+.003),bottom+r.uniform(.193,.30)),(r.uniform(.04,.202),.011,r.uniform(.013,.039)),tint(rust,r.uniform(.65,1.12)))
    # Continuous sloped glazing, metal pillars and gutter.
    topfront=front-(.40 if pickup else .47)
    toprear=cab+(.075 if pickup else .187)
    foot=w-.077;upper=w-.17
    solid([rect(cab,front,foot,height-.007,.06),rect(toprear,topfront,upper,roof-.066,.06)],glass,grain=.25)
    solid([rect(toprear-.045,topfront+.049,upper+.05,roof-.077,.084),rect(toprear,topfront,upper,roof,.08)],paint if not pickup else belt,grain=.11)
    for s in [-1,1]:
        for x,X in [(front-.041,topfront-.041),(cab+.04,toprear+.044)]+([] if pickup else [(-1.08,-1.08),(-.159,-.135)]):
            rail((x,s*foot,height-.024),(X,s*upper,roof-.047),.073,paint,.079)
        box(((front+cab)/2,s*foot,height+.014),(front-cab,.047,.042),frame)
        u=.36 if pickup else .22
        rail((front+.006,.39*s,height+.019),(front-(front-topfront)*u+.011,.63*s,height+(roof-height-.066)*u),.022,black)
    # Front, rear fascia and unlit lamps.
    box(((half+front)/2-.055,0,height+.012),(half-front-.235,w*1.62,.041),tint(paint,.87))
    box((half+.011,0,deck+.123),(.054,1.162,.232),black)
    for j in range(4):box((half+.043,0,deck+.033+j*.059),(.03,1.14,.018),metal)
    for x in [half,-half]:
        box((x,0,bottom+.147),(.146,1.985*w,.145),metal if x>0 else frame)
        box((x+math.copysign(.079,x),0,bottom+.153),(.021,.402,.095),cream)
    for s in [-1,1]:
        box((half+.024,s*.72,deck+.128),(.057,.237,.181),frame)
        box((half+.06,s*.72,deck+.14),(.023,.191,.125),lamp if s<0 else black)
        box((half+.051,s*.724,deck+.026),(.032,.178,.038),amber)
        box((-half-.01,s*(w-.15),deck+.064),(.033,.146,.253),red)
        box((-half-.032,s*(w-.15),deck+.129),(.016,.14,.04),amber)
    if pickup:
        box((-1.519,0,height+.015),(1.854,1.596,.045),frame)
        for s in [-1,1]:
            for x in [-2.37,-1.45,-.65]:box((x,s*.868,height+.13),(.058,.058,.36),metal)
            for level in [.075,.229]:box((-1.52,s*.86,height+level),(1.9,.047,.109),wood)
        for x,y in [(-.934,.31),(-1.862,-.216)]:
            box((x,y,height+.252),(.69,.701,.451),wood,(.12,),.24)
            for j in [-.228,.228]:box((x+j,y,height+.258),(.035,.82,.465),frame)
        for s in [-1,1]:box((.001,.4*s,roof+.099),(.25,.29,.186),amber)
        box((0,0,roof+.029),(.24,1.26,.068),frame)
    else:
        for s in [-1,1]:
            box((-.68,s*.601,roof+.061),(2.26,.037,.05),metal)
            box((-.68+.798*s,0,roof+.058),(.06,1.31,.061),metal)
            for x in [-1.478,.118]:box((x,s*.601,roof+.02),(.112,.085,.061),frame)
        for x in [-1.205,-.57]:box((x,0,roof+.064),(.06,1.225,.048),frame)
        box((-.88,0,roof+.191),(1.11,.811,.212),ink('665f50'),(.041,),.24)
        for x in [-1.205,-.57]:box((x,0,roof+.192),(.037,.871,.227),frame)
    return M
def audit(m):
    E=collections.Counter()
    for t in m['f']:
        a,b,c=[m['p'][i]for i in t]
        v=[math.dist(a,b),math.dist(b,c),math.dist(c,a)]
        assert sum(v)-2*max(v)>1.e-8,(t,v)
        E.update(zip(t,t[1:]+t[:1]))
    assert all(v==E[(b,a)]==1 for (a,b),v in E.items())
    return [[min(v),max(v)]for v in zip(*m['p'])]
if __name__=='__main__':
    for k,pickup in [('Service',True),('Wagon',False)]:
        m=vehicle(pickup)
        print(k,len(m['f']),audit(m))
        Path(__file__).with_name(k+'.json').write_text(json.dumps(m,separators=(',',':')),encoding='utf8')
