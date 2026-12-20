import sys; sys.path.insert(0,'/home/user/outils')
from fit4 import *
X=np.array([1.12497118,0.03369943,0.05441482,1.21609674,4.30503891,0.01933567,0.63173525,0.28362024])
def mC(k,verbose=False):
    x=X.copy(); x[0]*=k[0]; x[2]*=k[1]; x[5]*=k[1]; x[7]*=k[1]; x[3]*=k[2]; x[6]*=k[2]
    p=dict(ta=x[0],beta=x[1],tr1=x[2],gam=x[3],tc=x[4],tr2=x[5],gam3=x[6],tr3=x[7])
    gr=sim4(LC,p,3.5,-20.15); tm,gm=traj('C'); i0=int(T_BURST*FS)
    gs=np.interp(tm/1000+T_BURST,np.arange(len(gr))/FS,gr)-gr[i0-1]
    a,r,_=times(gr,T_BURST+4,2); a2,r2,_=times(gr,56.5-11+0.5+0.7*4,0.2,rw=0.49)
    if verbose: print(k,'long %.1f/21.0 %.1f/56.1 short %.1f/6.25 %.1f/45.9'%(a,r,a2,r2),'rms %.2f max %.2f'%(np.sqrt(np.mean((gs-gm)**2)),np.abs(gs-gm).max()))
    return np.concatenate([gs-gm,3*np.log([a/21,r/56.1,a2/6.25,r2/45.9])])
r=least_squares(lambda k:mC(np.abs(k)),[0.7,0.7,0.8],diff_step=0.05,max_nfev=60); mC(np.abs(r.x),True)
