import sys; sys.path.insert(0,'/home/user/outils')
import numpy as np, json
from sim_q import *
from scipy.optimize import least_squares
M=json.load(open('/home/user/la/mesures.json'))
def traj(nm):
    t=np.array(M[nm]['traj'],float); g=-(t[:,1]-t[0,1]); return t[:,0],g
CASES=[('v3',5.3,-13.27,False,(48.9,89.2),(6.88,55.0)),('r10',7.7,-13.85,False,(16.4,80.),(2.75,52.3))]
LC=seq_C(); LD=seq_D()
def model(x,verbose=False):
    p=dict(ta=x[0],beta=x[1],tr1=x[2],gam=x[3],tc=x[4],tr2=x[5],gam3=x[6],tr3=x[7])
    res=[]
    for nm,R,T,sl,lt,st in CASES:
        gr=sim4(LC,p,R,T)
        tm,gm=traj(nm); i0=int(T_BURST*FS)
        gs=np.interp(tm/1000+T_BURST,np.arange(len(gr))/FS,gr)-gr[i0-1]
        res.append((gs-gm)*1.0)
        a,r,_=times(gr,T_BURST+4,2); a2,r2,_=times(gr,56.5-11+0.5+0.7*4,0.2,rw=0.49)
        res.append(np.array([np.log(a/lt[0]),np.log(r/lt[1]),np.log(a2/st[0]),np.log(r2/st[1])])*3)
        if verbose: print(nm,'long att %.1f/%.1f rel %.1f/%.1f  short att %.1f/%.1f rel %.1f/%.1f'%(a,lt[0],r,lt[1],a2,st[0],r2,st[1]),'traj rms %.2f max %.2f'%(np.sqrt(np.mean((gs-gm)**2)),np.abs(gs-gm).max()))
    gr=sim4(LD,p,5.3,-13.27,True); tm,gm=traj('D1'); gs=np.interp(tm/1000+3.0,np.arange(len(gr))/FS,gr)-gr[int(3*FS)-1]
    res.append((gs-gm)*0.0)
    if verbose: a,r,_=times(gr,3.0,2); print('D1 att %.1f/178.8 rel %.1f/81.4'%(a,r),'traj rms %.2f'%np.sqrt(np.mean((gs-gm)**2)))
    return np.concatenate(res)
x0=[2.03,0.069,0.054,0.6,2.0,0.1,0.15,0.4]
if __name__=='__main__':
    r=least_squares(lambda x:model(np.abs(x)),x0,diff_step=0.05,max_nfev=150)
    x=np.abs(r.x); print('x',x); model(x,True)
