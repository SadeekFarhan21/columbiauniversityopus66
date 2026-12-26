"""Wheel shared by all cars: tyre with tread, rim, brake disc and caliper. The axle is the x axis, x points out of the car, the middle of the tyre is 0.
wheel(style) -> [(material, mesh)] of what turns; brake(front) -> what stands still. The rim is a drawing of our own; other cars get another `style`"""
import numpy as np, shapely; from shapely.geometry import Polygon, Point; from shapely.ops import unary_union; from scipy.interpolate import PchipInterpolator, CubicSpline
from car_mesh import *; from car_shell import RIM,BLACK,TYRE,STEEL,DARK,BAR
R=.3265; B=.216      # tyre: radius, breadth (215/55 R 17)
def tyre(pitches=74,fine=True):
    """turned profile; four grooves round it, slots across the shoulders, slanted cuts in the ribs"""
    s=CubicSpline(np.arange(8),A([[.0925,.2195],[.1010,.2300],[.1068,.2480],[.1085,.2680],[.1062,.2880],[.1000,.3045],[.0925,.3140],[.0840,.3190]])); side=s(np.linspace(0,7,64 if fine else 7)); g=[.0215,.0600]; e=.0042
    x=np.r_[np.linspace(-.080,.080,41),*[[k+d for d in (-e-.0008,-e+.0006,e-.0006,e+.0008)] for k in (-g[1],-g[0],g[0],g[1])]] if fine else np.linspace(-.076,.076,6); x=np.unique(np.round(x,5)); r=lambda x:R-.0012*(x/.05)**2-.0040*np.clip((np.abs(x)-.055)/.029,0,1)**2.2
    P=np.r_[[[.078,.2160]],side,np.stack([x,r(x)],1)[::-1],side[::-1]*[-1,1],[[-.078,.2160]]]
    if fine: rib=lambda q,c,w,h:h*np.exp(-((q[:,1]-c)/w)**4); q=P; P=P+np.stack([np.sign(q[:,0])*np.where(np.abs(q[:,0])>.085,rib(q,.2335,.0030,.0018)+rib(q,.2960,.0022,.0008)+rib(q,.3020,.0022,.0008),0),0*q[:,0]],1)
    m=pitches*10 if fine else 40; u=(np.arange(m)/m)%1; a=u*2*np.pi
    if fine: w=np.tile(A([0,.045,.060,.075,.19,.32,.47,.4895,.508,.75]),pitches); a=(np.repeat(np.arange(pitches),10)+w)/pitches*2*np.pi
    d=np.zeros((len(P),m)); X_,R_=P[:,0],P[:,1]
    if fine:
        ax=np.abs(X_); top=R_>.309; ph=(a*pitches/(2*np.pi)); box=lambda f,c,w:np.abs((f-c+.5)%1-.5)<w
        for k in g: d+=(.0072*(np.abs(ax-k)<e)*top)[:,None]
        sh=(ax>g[1]+e+.002)&(R_>.3065); f=(ax*2.2)[:,None]+0*ph; o=np.sign(X_)[:,None]; d=np.maximum(d,np.where(sh[:,None]&box(ph+.25*(o>0),.0675,.020),.0060*np.clip((R_-.3065)/.008,0,1)[:,None],0)); rib=(ax<g[1]-e-.002)&top; d=np.maximum(d,np.where(rib[:,None]&box(ph,.4895,.012),.0040,0)); del f
    a=a+(.42*2*np.pi/pitches*np.sin(np.clip(X_/g[1],-1,1)*np.pi)[:,None] if fine else np.zeros((len(P),1)))      # the cuts run aslant
    c,s_=np.cos(a),np.sin(a); rr=R_[:,None]-d; W=np.stack([np.broadcast_to(X_[:,None],rr.shape),rr*c,rr*s_],-1); T=quads(len(P),m); X=W.reshape(-1,3); N=smooth(X,T); 
    if (N*(X*[1,1,1]-0)).sum()<0: N=-N
    return wind(X,N,T)
def outline(style='five'):
    """the face of the rim as a drawing (y,z): ring, spokes, hub, with the holes for the bolts"""
    r_=np.linspace(.050,.200,24); arm=lambda a,c,w,s=1:(lambda t,q:Polygon([(r*np.cos(a+u),r*np.sin(a+u)) for r,u in [*zip(r_,s*t+q/r_),*list(zip(r_,s*t-q/r_))[::-1]]]))(PchipInterpolator(*np.transpose(c))(r_),PchipInterpolator(*np.transpose(w))(r_)); L=[Point(0,0).buffer(.2125,96).difference(Point(0,0).buffer(.1930,96)),Point(0,0).buffer(.0760,64)]
    if style=='five':      # five pairs of slim spokes, each pair opening towards the ring
        for k in range(5):
            a=2*np.pi*k/5+np.pi/2
            for s in (1,-1): L.append(arm(a,[(.050,.155),(.090,.140),(.140,.175),(.200,.255)],[(.050,.0150),(.090,.0125),(.140,.0118),(.180,.0130),(.200,.0170)],s))
    else:      # nine single spokes, broader outside, slightly swept
        for k in range(9): a=2*np.pi*k/9+np.pi/2; L.append(arm(a,[(.050,0.),(.100,.03),(.150,.09),(.200,.18)],[(.050,.0150),(.100,.0115),(.150,.0122),(.200,.0185)]))
    p=unary_union(L); p=p.buffer(.005,12).buffer(-.009,12).buffer(.004,12); b=[Point(.0560*np.cos(a),.0560*np.sin(a)).buffer(.0125,16) for a in np.pi/2+np.pi/5+2*np.pi*np.arange(5)/5]; return p.difference(unary_union(b))
def wheel(style='five',fine=True):
    p=outline(style); shapely.prepare(p); hub=Point(0,0).buffer(.082); h_=PchipInterpolator([0,.045,.076,.11,.15,.185,.200,.2125,.23],[.0620,.0620,.0650,.0735,.0835,.0905,.0930,.0945,.0945]); bd=p.boundary
    def face(q): r=np.linalg.norm(q,axis=1); d=np.minimum(shapely.distance(shapely.points(q),bd),.011)/.011; k=np.clip((r-.070)/.02,0,1)*np.clip((.196-r)/.01,0,1); return np.c_[h_(r)-.0052*(1-d)**2*k,q]
    m,hh=(140,.005) if fine else (40,.030); o=[(TYRE,tyre(fine=fine))]
    o.append((RIM,plate(p,face,h=hh,step=.0035 if fine else .018,R=.0022,wall=lambda q:.030-.012*(np.linalg.norm(q,axis=1)<.080),back=[-1,0,0],turn=4 if fine else 1)))
    lip=[[.0925,.2125],[.0960,.2135],[.0985,.2165],[.0990,.2205],[.0975,.2235],[.0945,.2240],[.090,.2215],[.084,.2175]]; o.append((RIM,turned(lip[::-1] if fine else lip[::-3],m)))
    o.append((RIM,turned([[.0930,.2130],[.0860,.2065],[.0600,.1990],[.0350,.1880],[-.0550,.1880],[-.0750,.2000],[-.0980,.2060],[-.1010,.2230],[-.0960,.2240]],m)))      # the bed, seen between the spokes
    a=np.linspace(0,np.pi/2,7); cap=[[.0690+.0028*np.cos(t),.0285*np.sin(t)] for t in a]; o.append((RIM,turned([[.0600,.0300],[.0683,.0300],[.0690,.0285]][:0]+cap+[[.0676,.0296],[.0600,.0296]],m//2 if fine else 16)))
    for a in np.pi/2+np.pi/5+2*np.pi*np.arange(5)/5:      # bolts: six-sided head with a shoulder, in its hole
        s=np.linspace(0,2*np.pi,24,endpoint=False); hx=.0082/np.maximum(np.cos((s+np.pi/6)%(np.pi/3)-np.pi/6),.5); g=lambda x,r:np.stack([np.full(24,x),.0560*np.cos(a)+r*np.cos(s),.0560*np.sin(a)+r*np.sin(s)],1); o.append((STEEL,closed(np.stack([g(.040,.0118),g(.0465,.0118),g(.0472,.0110),g(.0472,hx),g(.0605,hx),g(.0620,hx*.92),g(.0622,hx*.55),g(.0615,hx*.5)]) if fine else np.stack([g(.046,hx)[::4],g(.061,hx)[::4]]),[.05,.0560*np.cos(a),.0560*np.sin(a)])))
    o.append((BLACK,turned([[.0420,.0790],[.0420,.0]][::-1],24)))
    if fine: b=np.pi/2+.62; d=A([0,np.cos(b),np.sin(b)]); C=A([[.0600,0,0]])+d*.1975+np.linspace(0,1,8)[:,None]*(A([.034,0,0])-d*.010); o.append((BLACK,tube(C,[.0055,.0055,.0045,.0040,.0040,.0040,.0046,.0044])))
    return o
def brake(front=True,fine=True):
    """disc with its bell and the caliper over it; it stands behind the axle in front and ahead of it at the back"""
    r=.148 if front else .140; m=140 if fine else 32; x0=.030; o=[(STEEL,turned([[x0+.0125,.0780],[x0+.0125,.0830],[x0+.0130,.0850],[x0+.0130,r-.002],[x0+.0115,r],[x0+.0045,r]],m)),(DARK,turned([[x0+.0045,r],[x0+.0045,r-.010],[x0-.0045,r-.010],[x0-.0045,r]],m)),(STEEL,turned([[x0-.0045,r],[x0-.0115,r],[x0-.0130,r-.002],[x0-.0130,.060]],m)),(DARK,turned([[.0420,.020],[.0420,.0760],[.0400,.0780],[x0+.0125,.0780]],m))]
    s=1. if front else -1.; w=.52 if front else .40; n=26 if fine else 4; t=np.linspace(-1,1,n); u=np.sign(t)*(1-(1-np.abs(t))**1.5); a=np.radians(12)+u*w; q=np.clip(1-np.abs(u)**8,.0,1)**.5; k=40 if fine else 8; f=np.linspace(0,2*np.pi,k,endpoint=False); X0,X1=-.034,.0585; ri,ro=r-.052,r+.016
    W=[]
    for ai,qi in zip(a,q): rm=.5*(ri+ro); hr=.5*(ro-ri)*(.80+.20*qi); hx=.5*(X1-X0)*(.72+.28*qi); x=.5*(X0+X1)+hx*sq(np.cos(f),.42); rr=rm+hr*sq(np.sin(f),.42); W.append(np.stack([x,s*rr*np.cos(ai),rr*np.sin(ai)],1))
    o.append((BAR,closed(np.stack(W),np.concatenate(W).mean(0))))
    if fine:      # two bosses on its face, and the dust shield behind the disc
        for d in (-.24,.24): c=A([X1-.004,s*(r-.018)*np.cos(np.radians(12)+d*w/.52),(r-.018)*np.sin(np.radians(12)+d*w/.52)]); X,N,T=turned([[0,.0185],[.0060,.0180],[.0075,.0160],[.0075,.0]][::-1],30); o.append((BAR,(X+c,N,T)))
    o.append((DARK,turned([[-.012,.02],[-.012,r+.004],[.004,r+.006]],m))); return o
if __name__=='__main__':
    for f in (True,False): w,b=wheel(fine=f),brake(fine=f); print('fine' if f else 'near',count(w),count(b),[(t,len(m[2])) for t,m in w+b])
