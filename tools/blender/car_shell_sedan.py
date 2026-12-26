"""The sedan: its finished shape (car_sedan_shape.npz: skin, curves, junctions; our own drawing, metres), what is pressed into the skin, and which panels lie between the curves.
python3 car_shell_sedan.py out.pkl builds it; python3 car_check.py out.pkl builds and checks it. The skin comes from car_skin.fair()."""
import sys,os,pickle,numpy as np; from car_shell import *; from car_skin import Skin, nm, ss; from car_mesh import *; from car_form import *
A=np.array; YZ=(1,2)
HUB=(-1.3885,1.4185); HANDLES=((.140,.848),(1.182,.892))      # front and rear axle; middle of the door handles (y,z)
SHAPE=os.path.join(os.path.dirname(os.path.abspath(__file__)),'car_sedan_shape.npz')
def through(*ps): return np.concatenate([np.atleast_2d(np.asarray(p,float)) for p in ps])
def save(f,S,c,g,div):
    """the finished shape: nodes of the skin, and every curve as places (u,v) on it"""
    np.savez_compressed(f,X=S.G.astype(np.float32),names=np.array(list(c)),info=np.array([[x.gap,x.mid,x.flange] for x in c.values()]),count=np.array([len(x.sp.x) for x in c.values()]),q=np.concatenate([x.sp(x.sp.x) for x in c.values()]).round(6),places=np.array(list(g)),place=np.array([float(v) for v in g.values()]),div=np.round(div,5))
def load(f=SHAPE):
    z=np.load(f); X=z['X'].astype(float); S=Skin(X.reshape(-1,3).copy(),*X.shape[:2]); forms(S); c={}; o=np.r_[0,np.cumsum(z['count'])]
    for n,(gap,mid,fl),a,b in zip(z['names'],z['info'],o[:-1],o[1:]): x=Curve.__new__(Curve); x.S,x.name,x.gap,x.mid,x.flange=S,str(n),gap,bool(mid),fl; x.set(z['q'][a:b]); c[str(n)]=x
    g=dict(zip([str(n) for n in z['places']],z['place'].tolist())); g['div']=z['div']; return S,c,g
def S_side(S,yz):
    """points on the left flank with these y,z (start for the search)"""
    yz=np.asarray(yz,float); X=S.G.reshape(-1,3); k=X[:,0]>.45; X=X[k]; return np.c_[X[cKDTree(X[:,1:]).query(yz)[1]][:,0],yz]
def forms(S):
    """what is pressed into the skin. Every part takes it from the skin, so nothing gets out of line. Own lines, given as a few points each"""
    step=lambda x,a,b:ss((x-a)/(b-a)); at=lambda P:S.ev(S.find(np.asarray(P,float))); flank=lambda yz:S.ev(S.find(S_side(S,np.asarray(yz,float)),YZ))
    def flare(Y):
        y,z=Y[:,1],Y[:,2]; side=step(np.abs(Y[:,0]),.55,.70); o=np.zeros(len(Y))
        for k in HUB: r=np.maximum(np.hypot(y-k,z-.367)-.372,0); o+=(.008 if k<0 else .006)*np.exp(-(r/.085)**2)*step(z,.22,.40)*(1-step(z,.74,.90))*side
        return o
    F=[flare]; mir=lambda P:np.r_[P[::-1][:-1]*[-1,1,1],P]; smooth=lambda P,n=200:(lambda t,u:CubicSpline(t,P)(u))(np.linspace(0,1,len(P)),np.linspace(0,1,n))
    # shoulder: from the head lamp to the tail lamp
    y=np.linspace(-1.86,2.05,160); z=np.polyval(np.polyfit([-1.86,-1.74,-1.2,-.9,-.5,.35,1.15,1.38,1.73,2.05],[.827,.837,.872,.889,.909,.950,.994,1.006,1.018,1.026],4),y); HP=[(-1.84,0),(-1.60,.0060),(-1.0,.0095),(1.43,.0095),(1.80,.0050),(2.00,0)]; X=flank(np.stack([y,z],1)); z=z-PchipInterpolator(*np.transpose([(-1.9,0),*HP,(2.1,0)]))(y)*S.nrm0(S.find(X))[:,2]      # so that the finished edge, not its foot, runs as drawn
    l=Line(S,flank(np.stack([y,z],1))); F.append(Crease(l,course(l,HP),.115,.21,.006))
    # low on the doors, rising to the rear wheel
    y=np.linspace(-.835,1.11,120); z=PchipInterpolator([-.835,-.5,0,.47,.83,1.11],[.412,.400,.406,.434,.480,.545])(y); l=Line(S,Cv(flank(np.stack([y,z],1)),7).f); F.append(Crease(l,course(l,[(-.815,0),(-.38,.0095),(.42,.0120),(.78,.0085),(1.10,0)]),.21,.105,.006))
    # boot lid: a lip where the lid turns down, on its own line, undercut below
    e=Cv(mir(smooth(A([[0,2.333,1.071],[.20,2.331,1.0705],[.40,2.311,1.065],[.56,2.266,1.048],[.68,2.205,1.020],[.76,2.135,.992]]))),12).f; e=e[e[:,0]>=0]; l=Line(S,np.r_[[[0,*e[0,1:]]],e]); F.append(Crease(l,course(l,[(0,.043),(.30,.042),(.48,.035),(.60,.018),(.70,0)],0),.125,course(l,[(0,.135),(.5,.125),(.7,.09)],0),.006))
    # rear bumper: ledge under the boot, a crisp edge that comes out of the wheel arch, an upright face below it
    e=smooth(A([[0,2.415,.603],[.30,2.415,.604],[.52,2.382,.607],[.67,2.298,.612],[.78,2.18,.617],[.845,2.05,.620],[.88,1.90,.619],[.90,1.75,.614],[.912,1.61,.606]])); l=Line(S,Cv(np.r_[e[::-1][:-1]*[-1,1,1],e],12).f[400:]*[1,1,1]); l=Line(S,np.r_[[[0,l.f(0.)[1],l.f(0.)[2]]],l.f(np.linspace(.02,l.len,150))])
    F.append(Crease(l,course(l,[(1.63,.010),(1.78,.011),(2.05,.015),(2.30,.020),(2.41,.021)]),course(l,[(1.63,.055),(1.83,.060),(2.05,.090),(2.18,.115),(2.30,.120),(2.38,.090),(2.415,.075)]),.28,.006))
    # front bumper: the edge of the chin, under the lower mouth and round to the wheel arch
    e=Cv(mir(smooth(A([[0,-2.355,.236],[.22,-2.336,.2365],[.42,-2.300,.239],[.58,-2.232,.245],[.69,-2.135,.254],[.765,-2.02,.266],[.835,-1.90,.279],[.872,-1.80,.288]]))),12).f; e=e[e[:,0]>=0]; l=Line(S,np.r_[[[0,*e[0,1:]]],e]); F.append(Crease(l,course(l,[(-2.35,.0095),(-2.23,.0100),(-2.0,.0080),(-1.81,.0055)]),course(l,[(-2.35,.024),(-2.28,.030),(-2.2,.055),(-1.81,.070)]),.060,.003,p=2.4)); F[-1].wide=[-.012,-.022,-.034,.0115]
    # number plate: a flat pocket in the lid
    p=rounded([[-.215,.705],[.215,.705],[.235,.848],[-.235,.848]],.018); p=p[p[:,0]>=0]; p=p[np.argsort(np.arctan2(p[:,1]-.776,p[:,0]))]; p=np.r_[[[0,p[0,1]]],p[1:-1] if p[0,0]<1e-6 else p,[[0,p[-1,1]]]]; X=S.ev(S.find(np.c_[p[:,0],np.full(len(p),2.37),p[:,1]],(0,2))); F.append(Pocket(Line(S,X,close=S.ev(S.find([[0,2.37,.776]],(0,2)))[0]),.008,.012,.30))
    # hollows behind the door handles
    for y0,z0 in HANDLES: a=np.linspace(0,2*np.pi,90); p=np.stack([y0+.074*np.sign(np.cos(a))*np.abs(np.cos(a))**.8,z0-.002+.034*np.sin(a)],1); F.append(Pocket(Line(S,flank(p),close=flank([[y0,z0]])[0]),.017,.030,.10,cup=True))
    # sill: a face with an edge of its own; wheel arch lips
    y=np.linspace(-.96,1.05,90); l=Line(S,Cv(flank(np.stack([y,.250+.010*(y-1.)/2],1)),5).f); F.append(Crease(l,course(l,[(-.96,.0035),(-.6,.0055),(.7,.0055),(1.0,.0035)]),.030,.05,.004))
    return press(S,F)
def panels(S,c,g,only=None):
    s=lambda n,a=None,b=None:Seg(c[n],a,b); r=rev; P=[]; G=type('G',(),g); big={('archF','lowF'):.012,('archF','sill'):.012,('archR','sill'):.012,('archR','val'):.012,('mouthT','mouthS'):.014,('mouthS','mouthB'):.014,('door','belt'):.0045}
    def pan(n,tag,segs,**k): (only is None or n in only) and P.append(Panel(S,n,tag,segs,rho={**big,**k.pop('tight',{})},**k))
    both=lambda *n:(lambda X:np.r_[X,X*[-1,1,1]])(np.concatenate([c[k].p(np.linspace(0,c[k].len,150)) for k in n]))
    pan('bonnet',BODY,[s('bonF'),s('lampT',0,G.t1),s('bonS'),r(c['cowl']),r(c['m_bon'])]); pan('lamp',LAMP,[s('lampT'),r(c['lampB']),r(c['lampI'])],h=.009,flange=.005)
    pan('wing',BODY,[s('bonS'),s('wsS',0,G.tw),s('foot'),s('door',0,G.td5),s('sillJ'),r(c['archF'],G.ta6,G.ta1),r(c['bumF']),s('lampB',G.tl2),r(c['lampT'],None,G.t1)])
    pan('bumper front',BODY,[s('slotB'),s('lampB',0,G.tl2),s('bumF'),r(c['archF'],G.ta1,0),r(c['lowF']),r(c['m_lip']),s('mouthB'),r(c['mouthS']),r(c['mouthT']),r(c['m_beam'])],holes=[[s('cornO'),r(c['cornI'])]])
    pan('door front',BODY,[s('door',0,G.td7),r(c['pilB'],None,G.tpb),r(c['belt'],G.tbb,0)]); pan('door rear',BODY,[s('door',G.td7,G.td8),r(c['belt'],G.tb8,G.tbb),s('pilB',G.tpb)])
    pan('side',BODY,[r(c['foot']),s('wsS',G.tw),s('roofS'),s('rgS'),s('boot',0,G.tg1),r(c['tailT'],G.tt1,0),s('tailB',0,G.t14),r(c['bump']),r(c['archR'],G.ta3,0),r(c['sill']),r(c['archF'],None,G.ta6),r(c['sillJ']),s('door',G.td5,G.td8),r(c['dlo'])],holes=[c['flap']],tight={('bump','archR'):.012}); pan('flap',BODY,[c['flap']],h=.012)
    pan('roof',BODY,[s('head'),s('roofS'),r(c['hedR']),r(c['m_roof'])],h=.014); pan('screen',GLASS,[s('cowl'),s('wsS'),r(c['head']),r(c['m_scr'])],h=.016,sink=.0055,glass=Glass(both('cowl','wsS','head'),'mid',bow=.018)); pan('rear glass',GLASS,[s('hedR'),s('rgS'),r(c['glB']),r(c['m_rg'])],h=.016,sink=.006,glass=Glass(both('hedR','rgS','glB'),'mid',bow=.024))
    pan('boot upper',BODY,[s('glB'),s('boot',0,G.tg1),s('tailT',G.tt1),s('tailI',0,G.ts1),r(c['strT']),r(c['m_up'])]); pan('boot lower',BODY,[s('strB'),s('tailI',G.ts2),r(c['tailB'],None,G.tt2),s('boot',G.tg2),r(c['lidB']),r(c['m_lo'])]); pan('strip',BAR,[s('strT'),s('tailI',G.ts1,G.ts2),r(c['strB']),r(c['m_str'])],h=.008)
    pan('tail outer',RED,[r(c['tailT'],G.tt1,0),s('tailB',0,G.tt2),r(c['boot'],G.tg2,G.tg1)],h=.009,flange=.005); pan('tail inner',LAMP,[s('tailT',G.tt1),s('tailI'),r(c['tailB'],None,G.tt2),r(c['boot'],G.tg2,G.tg1)],h=.009,flange=.005)
    pan('bumper rear',BODY,[s('lidB'),r(c['boot'],None,G.tg2),r(c['tailB'],G.tt2,G.t14),r(c['bump']),s('archR',G.ta3),r(c['val']),r(c['m_bump'])],holes=[c['refl']],tight={('bump','archR'):.0022}); pan('reflector',RED,[c['refl']],h=.009,flange=.005)
    pan('valance',DARK,[s('val',0,G.tv),s('valE'),r(c['valB']),r(c['m_val'])],sink=.012,flange=.006); k1,k2=[Curve(S,n+'+',c[n].p(np.linspace(0,c[n].len,120)),.002,flange=.010) for n in ('cornO','cornI')]; pan('corner lamp',LAMP,[Seg(k1),r(k2)],sink=.014,h=.009,flange=.005)
    # ---- windows: frame with glass set in, all from the same belt, pillar and opening curves
    def pane(n,parts):
        K=[Curve(S,x.c.name+'+',x.c.p(np.linspace(x.a,x.b,max(8,int(abs(x.b-x.a)/.01)))),2*(w-R)) for x,w in parts]; o=Panel.__new__(Panel); o.S,o.name,o.rho,o.warn=S,n,{},[]; j=o.outline.__func__; q=j(o,[Seg(x) for x in K],False)['q']; W=o.warn; q=S.at(np.r_[q,q[:1]]); e=Curve(S,n,q,.0006,flange=.006); return e
    div=g['div']; dv=Curve(S,'div',np.r_[div[:1]+(div[:1]-div[4:5])*.3,div,div[-1:]+(div[-1:]-div[-5:-4])*.3],0.); 
    def cross(a,b): ta,tb=np.linspace(0,a.len,3000),np.linspace(0,b.len,3000); d,i=cKDTree(b.p(tb)).query(a.p(ta)); k=d.argmin(); return ta[k],tb[i[k]]
    d0,b0=cross(dv,c['belt']); d1,o1=cross(dv,c['door']); w1,w2,w3=.024,.052,.016
    sv=Curve(S,'corner',S.ev(S.find(S_side(S,A([[-.6835,1.20],[-.6675,1.06],[-.656,.92]])),YZ)),0.,k=1); a0,b1=cross(sv,c['dlo']); a1,b2=cross(sv,c['belt']); p1=pane('glass front',[(s('belt',b2,G.tbb),w3),(r(c['pilB'],G.tpb,0),w2),(r(c['dlo'],G.to7,b1),w1),(Seg(sv,a0,a1),.010)]); p2=pane('glass rear',[(s('belt',G.tbb,b0),w3),(Seg(dv,d0,d1),.010),(s('door',o1),w1),(r(c['dlo'],G.to9,G.to7),w1),(s('pilB',0,G.tpb),w2)]); p3=pane('glass small',[(s('belt',b0,G.tb8),w3),(s('door',G.td8,o1),w1),(Seg(dv,d1,d0),.010)])
    pan('frame front',DARK,[s('belt',0,G.tbb),r(c['pilB'],G.tpb,0),r(c['dlo'],G.to7,0)],holes=[p1],sink=.0015); pan('frame rear',DARK,[s('belt',G.tbb,G.tb8),s('door',G.td8),r(c['dlo'],G.to9,G.to7),s('pilB',0,G.tpb)],holes=[p2,p3],sink=.0015)
    [pan(x.name,GLASS,[x],sink=.0045,h=.012,glass=Glass(x.p(np.linspace(0,x.len,300)),'side')) for x in (p1,p2,p3)]
    pan('pane rear',DARK,[r(c['dlo'],None,G.to9),r(c['door'],None,G.td8)],sink=.0015); return P
def lamps(S,c,P):
    """what lies behind the lamp covers"""
    from car_lamp import Room; from shapely.geometry import Polygon,LineString; D={p.name:p for p in P}; o=[]; near=lambda X,n:cKDTree(c[n].p(np.linspace(0,c[n].len,300))).query(X)[0]
    def side(R,a,b,to,m): a,b,t=[R.flat([x])[0] for x in (a,b,to)]; d=nm(b-a); n=A([-d[1],d[0]]); n=n*np.sign((t-a)@n); return R.poly.buffer(-m).intersection(Polygon([a-d,b+d,b+d+n,a-d+n]))
    soft=lambda g,r=.006:(lambda q:max(getattr(q,'geoms',[q]),key=lambda t:t.area))(g.buffer(-r).buffer(r))
    if 'lamp' in D:      # head lamp: two projectors, turn light at the outer end, light guide along the lower edge and up the inner end
        R=Room(S,D['lamp']); h1,a=R.projector(.612,.7265,r=.0265,rim=.0065); h2,b=R.projector(.517,.7160,r=.0245,rim=.0065); y=lambda n,v:(lambda X:X[np.abs(X[:,1]-v).argmin()])(c[n].p(np.linspace(0,c[n].len,900))); t=soft(side(R,y('lampT',-1.975),y('lampB',-2.045),y('lampT',-1.80),.0245)); o+=a+b+R.reflector(t,deep=.022,bulb=AMBER)+[R.housing([h1,h2,t]),R.guide(.0135,.0170,lambda X:(near(X,'lampB')<near(X,'lampT'))&(X[:,1]<-1.86))]
    if 'tail outer' in D:
        R=Room(S,D['tail outer']); t=soft(R.poly.buffer(-.027),.008); o+=R.reflector(t,depth=.034,deep=.026)+[R.housing([t],((0,.0040),(.0015,.0110),(.0030,.0125),(.0090,.0135),(.0105,.0165),(.0220,.0330),(.0250,.0340))),R.guide(.0140,.0150,lambda X:near(X,'boot')>.018,tag=GLOWRED,r=.0050)]
    if 'tail inner' in D:      # upper half red, lower half the white reversing light
        R=Room(S,D['tail inner']); m=[.5*(c['tailT'].p(a)+c['tailB'].p(b))-[0,0,.012] for a,b in ((c['tailT'].len*.7,c['tailB'].len*.8),(c['tailT'].len*.97,c['tailB'].len*.97))]; T1,T2=soft(side(R,*m,c['tailT'].p(c['tailT'].len*.8),.022).buffer(-.004)),soft(side(R,*m,c['tailB'].p(c['tailB'].len*.85),.022).buffer(-.004)); o+=R.reflector(T1,depth=.034,deep=.020,tag=GLOWRED)+R.reflector(T2,depth=.034,deep=.024,bulb=GUIDE)+[R.housing([T1,T2],((0,.0040),(.0015,.0110),(.0030,.0125),(.0080,.0135),(.0095,.0165),(.0190,.0330),(.0220,.0340))),R.guide(.0125,.0150,lambda X:near(X,'boot')>.016,tag=GLOWRED,r=.0045)]
    if 'reflector' in D: R=Room(S,D['reflector']); o.append(R.sheet(R.poly,lambda p:.0045+.0008*np.abs(np.sin(np.pi*p[:,0]/.004))+.0008*np.abs(np.sin(np.pi*p[:,1]/.004)),GLOWRED,h=.0012,step=.002))
    if 'corner lamp' in D: R=Room(S,D['corner lamp']); o+=[R.housing([],((0,.0180),(.0015,.0230),(.0040,.0250),(.0120,.0340),(.0200,.0360)))]
    return o
def fittings(S,c,g,P):
    """glass borders, wipers, nets, trim, plates, cabin and underside: (pairs, single parts)"""
    from car_fit import Pane,wiper,honey,lining,plate_us,fin,flip; import car_inside as I; D={p.name:p for p in P}; o=[]; one=[]
    W=Pane(S,D['screen']); B=Pane(S,D['rear glass']); o+=[W.border(.080,.040,.030,patch=(.105,.135)),B.border(.050,.045,.045),W.inner(),B.inner()]
    for n in ('glass front','glass rear','glass small'): q=Pane(S,D[n]); o.append(q.inner()); n=='glass small' and o.append(q.border(.016,.016,.016,r=.008))
    e=W.half.exterior; X=np.asarray(e.segmentize(.004).coords); X=X[np.argsort(X[:,1])]; b=np.linspace(W.m0,X[:,1].max(),60); lo=np.array([X[np.abs(X[:,1]-v)<.008][:,0].min() for v in b]); low=lambda x:np.interp(x+W.m0,b,lo)
    one+=wiper(W,.640,-.010,(.020,.050),(.560,.012),low)+wiper(W,-.060,-.600,(.050,.022),(.020,.012),low)
    mouth=lambda a,s,l:np.r_[c[a].p(np.linspace(0,c[a].len,80)),c[s].p(np.linspace(0,c[s].len,30)),c[l].p(np.linspace(c[l].len,0,80))][:,[0,2]]; o+=[honey(S,mouth('mouthT','mouthS','mouthB')),honey(S,mouth('bonF','lampI','slotB'),back=.040,cell=.0125,wall=.0026,grow=.004)]
    zb=c['belt'].p(np.linspace(0,c['belt'].len,200)); o+=lining(S,[D[n] for n in ('roof','side','door front','door rear','frame front','frame rear','pane rear')],lambda X:.022+.045*ss((np.interp(X[:,1],zb[:,1],zb[:,2])-.012-X[:,2])/.10)*(np.abs(X[:,1]-.2)<1.17)); m=S.at(S.find([[0,2.37,.776]],(0,2)))[0]; n=S.nrm(S.find([[0,2.37,.776]],(0,2)))[0]; one+=plate_us(m+n*.0045,n); f=S.at(S.find([[x,-2.4,z] for x in (0,.07,.145) for z in np.linspace(.495,.640,9)],(0,2)))[:,1].min(); one+=plate_us(A([0,f-.012,.568]),[0,-1,.0]); one.append((DARK,rbox([0,f+.008,.568],[.26,.036,.11],.2))); one.append(fin(S,.93))
    d=dict(I.SEDAN,front=HUB[0],back=HUB[1]); a,b=I.cabin(d); u,v=I.under(d); return o+a+u,one+b+v
def flat(S,pts,h=.02,sink=0.):
    """mesh inside a closed line on the skin"""
    e=Curve(S,'x',through(pts,pts[:1]),0); p=Panel(S,'x',BLACK,[e],h=h); return p
def behind(S,c,g):
    """dark boxes behind the openings, arch liners, floor, the valance"""
    o=[]; line=lambda n,a,b,k=60:c[n].p(np.linspace(a,b,k))
    def rim(n,a,b,k,mid_,deep=.026,out=.003):
        """edge of an opening, set back behind the turned edge and a little outwards"""
        P,T_,N,B_=c[n].frame(np.linspace(a,b,k)); sg=np.sign(((P-mid_)*B_).sum(1)); X=P-N*deep+B_*(sg*out)[:,None]; return X
    def box(U,D,back,mirror=True):
        """U, D: rows of rims from the middle (or one end) outwards"""
        W=np.stack([U,U+back,.5*(U+D)+back*1.02,D+back,D],1)
        if mirror: W[0,:,0]=0
        o.append((BLACK,grid_(W,inward=.5*(U+D)+A(back)*.5)))
    def pair(up,side_,lo,back=0,k=60):
        m=.5*(c[up].p(c[up].len*.6)+c[lo].p(c[lo].len*.6)); l=c[side_].len; U=np.r_[rim(up,0,c[up].len,k,m),rim(side_,0,l*.5,16,m)[1:]]; D=np.r_[rim(lo,0,c[lo].len,k,m),rim(side_,l,l*.5,16,m)[1:]]; box(U,D,A([0,.11,0]))
    pair('bonF','lampI','slotB',0); pair('mouthT','mouthS','mouthB',0)
    m=.5*(c['cornO'].p(c['cornO'].len/2)+c['cornI'].p(c['cornI'].len/2)); box(rim('cornO',0,c['cornO'].len,50,m),rim('cornI',0,c['cornI'].len,50,m),A([-.02,.06,0]),False)
    def bar(up,side_,lo,t,h,deep,thick,k=110):
        """a bar from wall to wall of an opening, t of the way down, its face deep under the skin; it ends on the turned edge"""
        x=np.linspace(0,1,k); x=1-(1-x)**1.4; a,b,e=c[up],c[lo],c[side_]; M=(1-t)*a.p(x*a.len)+t*b.p(x*b.len); M=M+(x**6)[:,None]*(e.p(t*e.len)-M[-1]); q=S.find(M); q[0,1]=0; P,N=S.at(q),S.nrm(q); C=P-N*(deep+thick/2); T_=nm(np.gradient(C,axis=0)); T_[0]=[1,0,0]; Up=nm(np.cross(T_,N)); Up*=np.sign(Up[:,2:]); a_=np.linspace(0,2*np.pi,29); f=lambda v:np.sign(v)*np.abs(v)**.55; G=C[:,None]+N[:,None]*(thick/2*f(np.cos(a_)))[None,:,None]+Up[:,None]*(h/2*f(np.sin(a_)))[None,:,None]; G[0,:,0]=0; X,n,T2=grid_(G,inward=C); w=lambda v:v.reshape(G.shape); n=-n; T2=T2[:,::-1]; n=n.reshape(G.shape); n[0,:,0]=0; m_=nm(n[:,0]+n[:,-1]); n[:,0]=n[:,-1]=m_; o.append((BAR,(X,nm(n).reshape(-1,3),T2)))
    for t in (.24,.52,.80): bar('mouthT','mouthS','mouthB',t,.026,.008,.018)
    for t in (.36,.70): bar('bonF','lampI','slotB',t,.011,.006,.014)
    for n,y in (('archF',HUB[0]),('archR',HUB[1])):
        P=line(n,0,c[n].len,90); r=P-A([0,y,.36]); r[:,0]=0; r=nm(r); r[P[:,2]<.36]*=A([0,1,0]); r=nm(r); q=P+r*.010; q[:,2]=np.maximum(q[:,2],P[:,2].min()+.03); xs=np.linspace(0,1,8); W=np.stack([np.c_[(P[:,0]-.016)*(1-t)+.52*t,q[:,1:]] for t in xs],1); o.append((BLACK,grid_(W,inward=A([.7,y,.36])))); cap=np.stack([W[:,-1],np.c_[np.full(90,.52),np.full(90,y),np.full(90,.30)]],1); o.append((BLACK,grid_(cap,inward=A([.7,y,.36]))))
    from car_parts import handle,mirror; h,one=handle(S,*HANDLES[0],lock=True); o+=h+handle(S,*HANDLES[1])+mirror(S,[.80,-.775,1.000])
    return o,one
def grid_(W,inward):
    """grid as a mesh whose normals look at a point or a line of points"""
    W=np.asarray(W,float); N=nm(gnorm(W)); I=np.broadcast_to(np.asarray(inward)[...,None,:] if np.ndim(inward)==2 else inward,W.shape); f=np.sign(((I-W)*N).sum(-1).sum()); N=N*f; X=W.reshape(-1,3); n=N.reshape(-1,3); T=tri(*W.shape[:2]).copy(); g=np.cross(X[T[:,1]]-X[T[:,0]],X[T[:,2]]-X[T[:,0]]); b=(g*n[T].mean(1)).sum(1)<0; T[b]=T[b][:,::-1]; return X,n,T.astype(np.int32)
def main(out=None,shape=SHAPE):
    import time; t=time.time(); S,c,g=load(shape); tie_rows(S,c); P=panels(S,c,g); [print('!',w) for p in P for w in p.warn]; m=[]
    for p in P:
        a=merge(p.mesh()); m+=[(p.tag,a),(p.tag,(a[0]*[-1,1,1],a[1]*[-1,1,1],a[2][:,::-1]))]
    for n,x in c.items():
        if x.gap>0 and not x.mid: a=channel(x,skip=.007 if n=='lampB' else 0.); m+=[(BLACK,a),(BLACK,(a[0]*[-1,1,1],a[1]*[-1,1,1],a[2][:,::-1]))]
    o,one=behind(S,c,g); o+=lamps(S,c,P); a,b=fittings(S,c,g,P); o+=a; one+=b
    for t_,a in o: m+=[(t_,a),(t_,(a[0]*[-1,1,1],a[1]*[-1,1,1],a[2][:,::-1]))]
    import car_wheel as K; wheels=dict(wheel=K.wheel('five'),front=K.brake(True),rear=K.brake(False),places=[('front',.7915,HUB[0]),('rear',.7865,HUB[1])],z=.3225)
    print('panels',len(P),'triangles',sum(len(x[1][2]) for x in m),'%.0f s'%(time.time()-t)); out and pickle.dump((m,one,wheels),open(out,'wb')); return S,c,g,P,m
if __name__=='__main__': main(*sys.argv[1:])
