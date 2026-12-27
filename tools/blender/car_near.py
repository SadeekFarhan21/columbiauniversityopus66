"""The near version for the game out of the fine car, without opening a gap.
Both neighbours of a gap lose the SAME places along their common curve, so they still face each other point for point. Inside a panel points are
added where the coarse surface is furthest from the fine one, until it is within tol. Normals always come from the fine surface.
python3 car_near.py sedan|hatch [tol of the faces, tol of the edges, in mm]"""
import sys,numpy as np,shapely; from scipy.spatial import Delaunay,cKDTree; from shapely.geometry import Polygon; from car_shell import R; from car_mesh import wind,merge,nm
ROWS=[0,4,5]      # of the fine edge's cross-section: face, end of the rounding, foot of the flange
def places(x,tol,most=.30):
    """places along a curve: as few as keep the straight pieces within tol"""
    t=x.at_; P=x.p(t); keep=[0,len(t)-1]; todo=[(0,len(t)-1)]
    while todo:
        a,b=todo.pop()
        if b-a<2: continue
        d=nm(P[b]-P[a]); r=P[a+1:b]-P[a]; e=np.linalg.norm(r-(r@d)[:,None]*d,axis=1); k=e.argmax()+a+1
        if e.max()>tol or t[b]-t[a]>most: k=k if e.max()>tol else (a+b)//2; keep.append(k); todo+=[(a,k),(k,b)]
    return t[np.unique(keep)]
def thin_edges(p,keep):
    """which points of each outline stay: the common places, ends of parts, three points per corner"""
    out=[]
    for e in p.edges:
        n=e['name']; m=len(n); s=np.zeros(m,bool); cut=np.where(n!=np.roll(n,1))[0]; whole=not len(cut); cut=np.array([0]) if whole else cut
        for a,b in zip(cut,np.r_[cut[1:],cut[0]+m]):
            i=np.arange(a,b)%m
            if n[i[0]]=='corner': s[i[[0,-1]]]=1; s[i[len(i)//2]]|=len(i)>4; continue
            if n[i[0]] in keep: k=keep[n[i[0]]]; s[i]|=np.abs(e['t'][i][:,None]-k[None]).min(1)<1e-6
            else: s[i[::8]]=1
            if not whole: s[i[[0,-1]]]=1
        out.append(np.where(s)[0])
    return out
def near(p,keep,tol,turn=.12):
    """(mesh of the face, turned edges); turn: how far a normal may be off, in radians. p.miss: stretches of the outline that are no edge of the mesh"""
    F=p.fwd(p.q); sel=p.sel=thin_edges(p,keep); L=[p.off[k]+i for k,i in enumerate(sel)]; poly=Polygon(F[L[0]],[F[l] for l in L[1:]]); B=np.concatenate(L); poly=poly if poly.is_valid else poly.buffer(0); inn=np.arange(p.nb,len(F)); shapely.prepare(poly); inn=inn[shapely.contains_xy(poly,F[inn,0],F[inn,1])]; I=np.zeros(0,int)
    for k in range(60):
        V=np.r_[B,I]; D=Delaunay(F[V]); T=D.simplices; c=F[V][T].mean(1); inside=shapely.contains_xy(poly,c[:,0],c[:,1]); f=D.find_simplex(F[inn]); ok=(f>=0)&inside[f]; j,f=inn[ok],f[ok]
        if not len(j): break
        A_=D.transform[f]; b=np.einsum('nij,nj->ni',A_[:,:2],F[j]-A_[:,2]); b=np.c_[b,1-b.sum(1)]; e=np.abs(((np.einsum('ni,nij->nj',b,p.X[V[T[f]]])-p.X[j])*p.N[j]).sum(1))/tol; e=np.maximum(e,np.linalg.norm(nm(np.einsum('ni,nij->nj',b,p.N[V[T[f]]]))-p.N[j],axis=1)/turn) if turn else e; o=np.lexsort((-e,f)); first=np.r_[True,f[o][1:]!=f[o][:-1]]; w=o[first]; w=w[e[w]>1]
        if not len(w): break
        I=np.unique(np.r_[I,j[w]])
    T=T[inside]; have={(int(a),int(b)) for a,b in np.sort(np.r_[T[:,:2],T[:,1:],T[:,[0,2]]],1)}; p.miss=[]; o0=0
    for e,i in zip(p.edges,sel):
        for a,b in zip(range(len(i)),np.roll(np.arange(len(i)),-1)):
            if tuple(sorted((o0+a,o0+int(b)))) not in have: p.miss.append((e['name'][i[a]],e['name'][i[b]],e['t'][i[a]],e['t'][i[b]]))
        o0+=len(i)
    a=F[V][T]; u,v=a[:,1]-a[:,0],a[:,2]-a[:,0]; T=T[np.abs(u[:,0]*v[:,1]-u[:,1]*v[:,0])>1e-8]; face=wind(p.X[V],p.N[V],T); st=[]
    for k,(e,i) in enumerate(zip(p.edges,sel)):
        G=e['mouth'][i]; H=p.strips_n[k][i]; r=ROWS; G,H=G[:,r],H[:,r]; m,c=G.shape[:2]; fr=e['free'][i]; id_=np.arange(m*c).reshape(m,c); j=np.roll(np.arange(m),-1); use=~(fr|fr[j]); a_,b_=id_[use],id_[j][use]; t=np.concatenate([np.stack([a_[:,:-1],b_[:,:-1],b_[:,1:]],-1).reshape(-1,3),np.stack([a_[:,:-1],b_[:,1:],a_[:,1:]],-1).reshape(-1,3)]); st.append(wind(G.reshape(-1,3),H.reshape(-1,3),t))
    return face,st
def gaps(P,o,c):
    """width of every gap on the coarse mesh, measured every 5 mm between the straight pieces: (name, wanted, least, most) in mm"""
    E={}
    for p,_,_ in o:
        for e,i in zip(p.edges,p.sel): 
            for a,b in zip(i,np.roll(i,-1)):
                n=e['name'][a]
                if n==e['name'][b] and n in c and c[n].gap>0 and not e['free'][a] and abs(e['t'][a]-e['t'][b])<.5: E.setdefault(n,[]).append((p.name,e['t'][a],e['t'][b],e['mouth'][a,-2],e['mouth'][b,-2]))
    out=[]
    for n,q in E.items():
        D={}
        for name,ta,tb,A_,B_ in q: k=max(2,int(abs(tb-ta)/.005)); w=np.linspace(0,1,k)[:,None]; D.setdefault(name,[]).append((ta+(tb-ta)*w[:,0],A_*(1-w)+B_*w))
        D={k:(np.concatenate([a for a,_ in v]),np.concatenate([b for _,b in v])) for k,v in D.items()}; w=[]
        for i,(k,(t,X)) in enumerate(D.items()):
            for k2,(t2,X2) in list(D.items())[i+1:]:
                lo,hi=max(t.min(),t2.min())+.024,min(t.max(),t2.max())-.024; m=(t>lo)&(t<hi)
                if m.sum()<3: continue
                d,_=cKDTree(X2).query(X[m]); m2=d<.012; tr=c[n].frame(t[m][m2]); j=cKDTree(X2).query(X[m][m2])[1]; v=X2[j]-X[m][m2]; v=v-(v*tr[1]).sum(1,keepdims=True)*tr[1]; v=v-(v*tr[2]).sum(1,keepdims=True)*tr[2]; w.append(np.linalg.norm(v,axis=1)*1e3)
        if w and sum(map(len,w)): w=np.concatenate(w); out.append((n,c[n].gap*1e3,w.min(),w.max()))
    return out
def car(name='sedan',tol=.0025,etol=.001,turn=.12):
    import importlib; from car_body import load,tie_rows; M=importlib.import_module('car_shell_'+name); S,c,g=load(M.SHAPE,M.forms); tie_rows(S,c); P=M.panels(S,c,g); keep={n:places(x,etol) for n,x in c.items()}; o=[]
    for p in P: s=p.strips(); p.strips_n=[a[1].reshape(e['mouth'].shape) for a,e in zip(s,p.edges)]
    todo={p.name for p in P}; M_={}
    for k in range(9):      # where a panel cannot keep a stretch of its outline, that curve gets one more place, on both sides of the gap
        for p in P:
            if p.name in todo: M_[p.name]=near(p,keep,tol,turn)
        new=set(); left=[(p.name,)+m for p in P for m in p.miss]
        for _,n1,n2,a,b in left:
            if n1==n2 and n1 in c:
                t=c[n1].at_; t=t[(t>min(a,b)+1e-6)&(t<max(a,b)-1e-6)]
                if len(t): keep[n1]=np.unique(np.r_[keep[n1],t[np.abs(t-.5*(a+b)).argmin()]]); new.add(n1)
        if not new: break
        todo={p.name for p in P if any(np.isin(e['name'],list(new)).any() for e in p.edges)}
    if left: print('not kept:',[(q[0],q[1],q[2]) for q in left][:12])
    return S,c,P,[(p,)+M_[p.name] for p in P]
if __name__=='__main__':
    n=sys.argv[1] if len(sys.argv)>1 else 'sedan'; tol=float(sys.argv[2])*1e-3 if len(sys.argv)>2 else .0008; S,c,P,o=car(n,tol,float(sys.argv[3])*1e-3 if len(sys.argv)>3 else .001,float(sys.argv[4]) if len(sys.argv)>4 else .12); a=b=0
    for p,f,s in o: mid=np.abs(p.q[:,1]).min()<1e-9; x,y=len(f[2]),sum(len(t[2]) for t in s); a+=2*x; b+=2*y; print('%-14s face %5d edge %5d   (fine %6d)'%(p.name,x,y,len(p.T)))
    print('whole car: faces',a,'edges',b,'together',a+b)
    G=gaps(P,o,c); [print('%-6s wanted %.2f least %.2f most %.2f'%q) for q in G if max(q[1]-q[2],q[3]-q[1])>.3]; w=max(G,key=lambda q:max(q[1]-q[2],q[3]-q[1])); print('gaps: %d measured, worst %s: wanted %.2f, least %.2f, most %.2f mm; triangles worst case from the fine face %.1f mm'%(len(G),*w,tol*1e3))
