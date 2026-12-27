"""The hatchback: its finished shape (car_hatch_shape.npz; our own drawing, metres), what is pressed into the skin, and which panels lie between the curves.
python3 car_shell_hatch.py out.pkl builds it; python3 car_check.py out.pkl hatch builds and checks it"""
from car_body import *
HUB=(-1.31,1.34); HANDLES=((.085,.803),(1.030,.832)); TRACK=(.7700,.7650); RIMS='nine'; SHAPE=shape_of('car_hatch_shape.npz')
def forms(S):
    """what is pressed into the skin; own lines, given as a few points each"""
    step=lambda x,a,b:ss((x-a)/(b-a)); flank=lambda yz:S.ev(S.find(S_side(S,np.asarray(yz,float)),YZ)); mir=lambda P:np.r_[P[::-1][:-1]*[-1,1,1],P]; smooth=lambda P,n=200:(lambda t,u:CubicSpline(t,P)(u))(np.linspace(0,1,len(P)),np.linspace(0,1,n)); near=lambda P:S.ev(S.find(np.asarray(P,float)))
    def flare(Y):
        y,z=Y[:,1],Y[:,2]; side=step(np.abs(Y[:,0]),.55,.70); o=np.zeros(len(Y))
        for k in HUB: r=np.maximum(np.hypot(y-k,z-.367)-.372,0); o+=.009*np.exp(-(r/.075)**2)*step(z,.22,.40)*(1-step(z,.70,.86))*side
        return o
    F=[flare]; across=lambda pts,k=12:(lambda e:Line(S,np.r_[[[0,*e[0,1:]]],e]))((lambda e:e[e[:,0]>=0])(Cv(mir(smooth(A(pts,float))),k).f))
    # shoulder: out of the head lamp, rising to the tail lamp
    y=np.linspace(-1.52,1.62,160); z=np.polyval(np.polyfit([-1.52,-1.2,-.8,0,.8,1.3,1.62],[.806,.829,.848,.875,.905,.927,.940],3),y); HP=[(-1.50,0),(-1.25,.0055),(-.70,.0090),(1.05,.0100),(1.40,.0060),(1.58,0)]; X=flank(np.stack([y,z],1)); z=z-PchipInterpolator(*np.transpose([(-1.6,0),*HP,(1.7,0)]))(y)*S.nrm0(S.find(X))[:,2]; l=Line(S,flank(np.stack([y,z],1))); F.append(Crease(l,course(l,HP),.100,.19,.006))
    # low on the doors, climbing towards the rear wheel
    y=np.linspace(-.76,.90,120); z=PchipInterpolator([-.76,-.40,.10,.50,.90],[.372,.360,.372,.405,.475])(y); l=Line(S,Cv(flank(np.stack([y,z],1)),7).f); F.append(Crease(l,course(l,[(-.74,0),(-.35,.0100),(.30,.0130),(.62,.0085),(.88,0)]),.19,.085,.006))
    # spoiler: the roof runs out in an edge over the glass
    p=Cv(mir(near([[0,1.717,1.346],[.20,1.709,1.346],[.38,1.677,1.342],[.50,1.640,1.325],[.56,1.612,1.300]])),6).f; p=p[p[:,0]>=0]; l=Line(S,np.r_[[[0,*p[0,1:]]],p]); F.append(Crease(l,course(l,[(0,.022),(.35,.021),(.48,.014),(.545,0)],0),.11,.045,.006))
    # tailgate: one edge from lamp to lamp, above the plate
    l=across([[0,2.02,.888],[.10,2.02,.888],[.20,2.012,.886],[.30,2.00,.882],[.38,1.985,.876]],8); F.append(Crease(l,course(l,[(0,.010),(.18,.0095),(.30,.004),(.36,0)],0),.09,.150,.006))
    # rear bumper: a ledge under the tailgate, out of the wheel arch
    e=smooth(A([[0,2.130,.590],[.28,2.118,.591],[.50,2.075,.595],[.64,2.00,.601],[.745,1.89,.607],[.81,1.78,.609],[.85,1.66,.605],[.87,1.56,.598]])); l=Line(S,Cv(np.r_[e[::-1][:-1]*[-1,1,1],e],12).f[400:]); l=Line(S,np.r_[[[0,l.f(0.)[1],l.f(0.)[2]]],l.f(np.linspace(.02,l.len,150))]); F.append(Crease(l,course(l,[(1.58,.006),(1.75,.009),(1.95,.014),(2.12,.016)]),course(l,[(1.58,.05),(1.75,.055),(1.95,.075),(2.08,.075),(2.125,.055)]),.24,.006))
    # front bumper: the edge of the chin
    l=across([[0,-2.190,.238],[.20,-2.183,.2385],[.38,-2.155,.240],[.52,-2.090,.245],[.63,-1.995,.253],[.71,-1.89,.262],[.77,-1.79,.272]]); F.append(Crease(l,course(l,[(-2.19,.0085),(-2.08,.0085),(-1.9,.0060),(-1.80,.0040)]),course(l,[(-2.19,.024),(-2.12,.030),(-2.05,.055),(-1.80,.070)]),.060,.003,p=2.4)); F[-1].wide=[-.012,-.022,-.034,.0115]
    # nose: a crease from lamp to lamp; it runs into the lamps above their lower corner
    p=A([[0,-2.05,.622],[.13,-2.04,.623],[.26,-2.01,.632],[.36,-1.97,.653],[.43,-1.93,.683],[.49,-1.89,.708],[.54,-1.85,.724]]); X=smooth(p); X=S.ev(S.find(X,(0,2))); e=Cv(mir(X),8).f; e=e[e[:,0]>=0]; l=Line(S,np.r_[[[0,*e[0,1:]]],e]); F.append(Crease(l,course(l,[(0,.0170),(.24,.0165),(.36,.0135),(.42,.0100),(.47,.0045),(.53,0)],0),.080,course(l,[(0,.044),(.3,.046),(.45,.040)],0),.0028))
    # number plate: a flat pocket in the tailgate
    p=rounded([[-.215,.690],[.215,.690],[.232,.832],[-.232,.832]],.018); p=p[p[:,0]>=0]; p=p[np.argsort(np.arctan2(p[:,1]-.761,p[:,0]))]; p=np.r_[[[0,p[0,1]]],p[1:-1] if p[0,0]<1e-6 else p,[[0,p[-1,1]]]]; X=S.ev(S.find(np.c_[p[:,0],np.full(len(p),2.06),p[:,1]],(0,2))); F.append(Pocket(Line(S,X,close=S.ev(S.find([[0,2.06,.761]],(0,2)))[0]),.008,.012,.30))
    # hollows behind the door handles
    for y0,z0 in HANDLES: a=np.linspace(0,2*np.pi,90); p=np.stack([y0+.074*np.sign(np.cos(a))*np.abs(np.cos(a))**.8,z0-.002+.034*np.sin(a)],1); F.append(Pocket(Line(S,flank(p),close=flank([[y0,z0]])[0]),.017,.030,.10,cup=True))
    y=np.linspace(-.88,.96,90); l=Line(S,Cv(flank(np.stack([y,.250+.010*(y-.9)/2],1)),5).f); F.append(Crease(l,course(l,[(-.88,.0035),(-.5,.0055),(.6,.0055),(.92,.0035)]),.030,.05,.004))
    return press(S,F)
def panels(S,c,g,only=None):
    s=lambda n,a=None,b=None:Seg(c[n],a,b); r=rev; P=[]; G=type('G',(),g); big={('archF','lowF'):.012,('archF','sill'):.012,('archR','sill'):.012,('archR','val'):.012,('mouthT','mouthS'):.030,('mouthS','mouthB'):.030,('door','belt'):.0045,('bonF','lampI'):.006,('lampI','lampB'):.012}
    def pan(n,tag,segs,**k): (only is None or n in only) and P.append(Panel(S,n,tag,segs,rho={**big,**k.pop('tight',{})},**k))
    both=lambda *n:(lambda X:np.r_[X,X*[-1,1,1]])(np.concatenate([c[k].p(np.linspace(0,c[k].len,150)) for k in n]))
    pan('bonnet',BODY,[s('bonF'),s('lampT',0,G.t1),s('bonS'),r(c['cowl']),r(c['m_bon'])]); pan('lamp',LAMP,[s('lampT'),r(c['lampB']),r(c['lampI'])],h=.009,flange=.005)
    pan('wing',BODY,[s('bonS'),s('wsS',0,G.tw),s('foot'),s('door',0,G.td5),s('sillJ'),r(c['archF'],G.ta6,G.ta1),r(c['bumF']),s('lampB',G.tl2),r(c['lampT'],None,G.t1)])
    pan('bumper front',BODY,[s('bonF'),s('lampI'),s('lampB',0,G.tl2),s('bumF'),r(c['archF'],G.ta1,0),r(c['lowF']),r(c['m_lip']),s('mouthB'),r(c['mouthS']),r(c['mouthT']),r(c['m_beam'])],holes=[[s('cornO'),r(c['cornI'])]])
    pan('door front',BODY,[s('door',0,G.td7),r(c['pilB'],None,G.tpb),r(c['belt'],G.tbb,0)]); pan('door rear',BODY,[s('door',G.td7,G.td8),r(c['belt'],G.tb8,G.tbb),s('pilB',G.tpb)])
    pan('side',BODY,[r(c['foot']),s('wsS',G.tw),s('roofS'),s('boot',0,G.tg1),r(c['tailT'],G.tt1,0),s('tailB',0,G.t14),r(c['bump']),r(c['archR'],G.ta3,0),r(c['sill']),r(c['archF'],None,G.ta6),r(c['sillJ']),s('door',G.td5,G.td8),r(c['dlo'])],holes=[c['flap']],tight={('bump','archR'):.012}); pan('flap',BODY,[c['flap']],h=.012)
    pan('roof',BODY,[s('head'),s('roofS'),r(c['hedR']),r(c['m_roof'])],h=.014); pan('screen',GLASS,[s('cowl'),s('wsS'),r(c['head']),r(c['m_scr'])],h=.016,sink=.0055,glass=Glass(both('cowl','wsS','head'),'mid',bow=.018))
    pan('spoiler',BODY,[s('hedR'),s('boot',0,G.tgS),r(c['glT']),r(c['m_sp'])]); bt=c['boot'].p(np.linspace(G.tgS,G.tgB,120)); pan('rear glass',GLASS,[s('glT'),s('boot',G.tgS,G.tgB),r(c['glB']),r(c['m_rg'])],h=.016,sink=.006,glass=Glass(np.r_[both('glT','glB'),bt,bt*[-1,1,1]],'mid',bow=.016))
    pan('tailgate',BODY,[s('glB'),s('boot',G.tgB,G.tg1),s('tailT',G.tt1),s('tailI'),r(c['tailB'],None,G.tt2),s('boot',G.tg2),r(c['lidB']),r(c['m_lo'])])
    pan('tail outer',RED,[r(c['tailT'],G.tt1,0),s('tailB',0,G.tt2),r(c['boot'],G.tg2,G.tg1)],h=.009,flange=.005); pan('tail inner',RED,[s('tailT',G.tt1),s('tailI'),r(c['tailB'],None,G.tt2),r(c['boot'],G.tg2,G.tg1)],h=.009,flange=.005)
    pan('bumper rear',BODY,[s('lidB'),r(c['boot'],None,G.tg2),r(c['tailB'],G.tt2,G.t14),r(c['bump']),s('archR',G.ta3),r(c['val']),r(c['m_bump'])],holes=[c['refl']],tight={('bump','archR'):.0022}); pan('reflector',RED,[c['refl']],h=.009,flange=.005)
    pan('valance',DARK,[s('val',0,G.tv),s('valE'),r(c['valB']),r(c['m_val'])],sink=.012,flange=.006); k1,k2=[Curve(S,n+'+',c[n].p(np.linspace(0,c[n].len,120)),.002,flange=.010) for n in ('cornO','cornI')]; pan('corner lamp',DARK,[Seg(k1),r(k2)],sink=.014,h=.009,flange=.005)
    windows(S,c,g,pan,[[-.575,1.20],[-.560,1.06],[-.548,.90]]); return P
def lamps(S,c,P): return []
def nets(c):
    mouth=lambda a,s,l:np.r_[c[a].p(np.linspace(0,c[a].len,80)),c[s].p(np.linspace(0,c[s].len,30)),c[l].p(np.linspace(c[l].len,0,80))][:,[0,2]]
    return [(mouth('mouthT','mouthS','mouthB'),dict(back=.040,cell=.0330,wall=.0048,grow=.006))]
def fittings(S,c,g,P): from car_fit import honey; return [honey(S,l,**k) for l,k in nets(c)],[]
def behind(S,c,g):
    from car_parts import handle,mirror; O=Openings(S,c); O.pair('mouthT','mouthS','mouthB'); O.lens('cornO','cornI',[-.02,.06,0])
    O.arch('archF',HUB[0]); O.arch('archR',HUB[1]); h,one=handle(S,*HANDLES[0],lock=True); return O.o+h+handle(S,*HANDLES[1])+mirror(S,[.80,-.725,.957]),one
if __name__=='__main__': build(sys.modules[__name__],*sys.argv[1:])
