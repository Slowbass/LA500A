import numpy as np, json
FS=4000
def seq_C():
    # niveaux (dBFS crête équivalent sinus: on travaille en dBFS du sinus) de 11 s à 62.7 s
    segs=[]
    for k in range(20): segs.append((1.2,-40+2*k))
    segs.append((2.0,-200))           # 35..37 silence
    for k in range(4): segs+= [(2,-30),(2,-10)]
    segs.append((2,-30)); segs.append((1.5,-200))  # 55..56.5
    for k in range(6): segs+=[(0.5,-30),(0.2,-6)]
    L=np.concatenate([np.full(int(d*FS),v,float) for d,v in segs])
    return L  # t=0 <-> 11.0 s
T_BURST=39.0-11.0
def seq_D():
    segs=[(1.0,-200),(2,-30),(2,-10),(4,-30),(5,-200)]
    return np.concatenate([np.full(int(d*FS),v,float) for d,v in segs])
def sim(L,p,R,T,slow=False):
    # p: dict of params
    ta1=p['ta1']*(p['slowk'] if slow else 1); ta2=p['ta2']*(p['slowk'] if slow else 1)
    a1=1-np.exp(-1/(ta1*FS)); a2=1-np.exp(-1/(ta2*FS))
    r1=1-np.exp(-1/(p['tr1']*FS)); r2=1-np.exp(-1/(p['tr2']*FS))
    w=p['w']; K=p.get('knee',1.0)
    c1=c2=0.0; out=np.empty(len(L))
    for i,l in enumerate(L):
        c=c1+c2; gr=20*np.log10(1+c)
        o=l-gr-T
        kn = o if o>K/2 else ((o+K/2)**2/(2*K) if o>-K/2 else 0.0)
        g=min((R-1)*kn,40.0)
        ct=10**(g/20)-1
        t1=w*ct; t2=(1-w)*ct
        c1+= (t1-c1)*(a1 if t1>c1 else r1)
        c2+= (t2-c2)*(a2 if t2>c2 else r2)
        out[i]=gr
    return out
def times(gr,t0,dur_hi,FSx=FS,rw=1.5):
    # gr in dB (positive), burst starts at t0 (s) lasting dur_hi
    i0=int(t0*FSx); i1=int((t0+dur_hi)*FSx)
    g0=gr[i0-1]; gh=gr[i1-1]; d=gh-g0
    a=np.argmax(gr[i0:i1]>=g0+0.632*d)/FSx*1000
    rr=gr[i1:i1+int(rw*FSx)]; ga=gr[min(len(gr)-1,i1+int(rw*FSx))]
    r=np.argmax(rr<=gh-0.632*(gh-ga))/FSx*1000
    return a,r,d

def sim2(L,p,R,T,slow=False):
    ta=p['ta']*(p['slowk'] if slow else 1); b=p['beta']
    r1=1-np.exp(-1/(p['tr1']*FS)); rc=1-np.exp(-1/(p['tc']*FS)); r2=1-np.exp(-1/(p['tr2']*FS)); gam=p['gam']; K=1.0
    f=0.0; s=0.0; out=np.empty(len(L))
    for i,l in enumerate(L):
        c=max(f,s); gr=20*np.log10(1+c)
        o=l-gr-T
        kn = o if o>K/2 else ((o+K/2)**2/(2*K) if o>-K/2 else 0.0)
        g=min((R-1)*kn,40.0)
        ct=10**(g/20)-1
        if ct>f:
            fd=20*np.log10(1+f); ex=g-fd
            fd+= ex*(1-np.exp(-(1+b*ex*ex)/(ta*FS)))
            f=10**(fd/20)-1
        else:
            f+= (ct-f)*r1
        ts=gam*f
        s+= (ts-s)*(rc if ts>s else r2)
        out[i]=gr
    return out

def sim3(L,p,R,T,slow=False,cold=False):
    a=1-np.exp(-1/(p['ta']*FS))
    r1=1-np.exp(-1/(p['tr1']*FS)); rc=1-np.exp(-1/(p['tc']*FS)); r2=1-np.exp(-1/(p['tr2']*FS)); gam=p['gam']; cmin=p['cmin']; K=1.0
    f=cmin; s=cmin; out=np.empty(len(L))
    for i,l in enumerate(L):
        c=max(f,s); gr=20*np.log10(1+c)
        o=l-gr-T
        kn = o if o>K/2 else ((o+K/2)**2/(2*K) if o>-K/2 else 0.0)
        g=min((R-1)*kn,40.0)
        ct=max(10**(g/20)-1,cmin)
        if ct>f:
            f=np.exp(np.log(f)+a*(np.log(ct)-np.log(f)))
        else:
            f+= (ct-f)*r1
        ts=gam*f
        s+= (ts-s)*(rc if ts>s else r2)
        s=max(s,cmin)
        out[i]=gr
    return out

def sim4(L,p,R,T,slow=False):
    ta=p['ta']; b=p['beta']
    r1=1-np.exp(-1/(p['tr1']*FS)); rc=1-np.exp(-1/(p['tc']*FS)); r2=1-np.exp(-1/(p['tr2']*FS)); r3=1-np.exp(-1/(p['tr3']*FS)); gam=p['gam']; gam3=p['gam3']; K=1.0
    f=0.0; s=0.0; u=0.0; out=np.empty(len(L))
    for i,l in enumerate(L):
        c=max(f,s,u); gr=20*np.log10(1+c)
        o=l-gr-T
        kn = o if o>K/2 else ((o+K/2)**2/(2*K) if o>-K/2 else 0.0)
        g=min((R-1)*kn,40.0)
        ct=10**(g/20)-1
        if ct>f:
            fd=20*np.log10(1+f); ex=g-fd
            fd+= ex*(1-np.exp(-(1+b*ex*ex)/(ta*FS)))
            f=10**(fd/20)-1
        else:
            f+= (ct-f)*r1
        ts=gam*f
        s+= (ts-s)*(rc if ts>s else r2)
        tu=gam3*f
        u+= (tu-u)*(rc if tu>u else r3)
        out[i]=gr
    return out
