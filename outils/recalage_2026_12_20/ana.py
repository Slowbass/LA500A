import numpy as np, soundfile as sf, sys
SR=48000
def load(p):
    x,sr=sf.read(p,always_2d=True); assert sr==SR; return x[:,0]
def align(ref,out):
    n=SR*2; c=np.fft.irfft(np.fft.rfft(out[:n],2*n)*np.conj(np.fft.rfft(ref[:n],2*n)))
    lag=int(np.argmax(np.abs(c[:n]))); return out[lag:lag+len(ref)] if lag+len(ref)<=len(out) else np.pad(out[lag:],(0,lag+len(ref)-len(out))), lag
def rms(x): return np.sqrt(np.mean(x**2)+1e-30)
def db(v): return 20*np.log10(v+1e-30)
def analyse(ref,out):
    R={}
    # escalier : 11.0 s, 20 marches de 1.2 s
    st=[]
    for k in range(20):
        a=int((11.0+k*1.2+0.8)*SR); b=int((11.0+k*1.2+1.15)*SR)
        st.append((-40+2*k, db(rms(out[a:b])/rms(ref[a:b]))))
    R['stat']=st
    # trajectoire 1re salve longue (montée à 37.0+2 s = 39 s ?)
    # salves : 2 s à -30 puis 2 s à -10 : montée à 39.0
    t0=39.0; w=int(0.002*SR)
    tr=[]
    for tm in np.arange(-0.01,4.0,0.0025):
        a=int((t0+tm)*SR); 
        # gain instantané : enveloppe par fenêtre d'1 période (1 ms) 
        tr.append((tm*1000, db(rms(out[a:a+48])/rms(ref[a:a+48]))))
    R['traj']=np.array(tr)
    # 100 Hz
    h=[]
    for t in (62.7,65.2,67.7):
        a=int((t+1.0)*SR); b=a+int(0.5*SR); seg=out[a:b]*np.hanning(b-a); sp=np.abs(np.fft.rfft(seg)); f0=int(100*0.5)
        H=[sp[f0*k-2:f0*k+3].max() for k in range(1,6)]
        h.append((db(rms(out[a:b])/rms(ref[a:b])),)+tuple(db(H[k]/H[0]) for k in range(1,5)))
    R['h100']=h
    a=int(70.7*SR); b=int(75.7*SR); R['rose']=db(rms(out[a:b])/rms(ref[a:b]))
    return R
def show(R):
    print('stat', ' '.join('%d:%.2f'%s for s in R['stat']))
    tr=R['traj']
    print('traj',' '.join('%g:%.2f'%(t,np.interp(t,tr[:,0],tr[:,1])) for t in [5,10,20,30,50,75,100,200,500,1000,1990,2010,2020,2050,2100,2200,2400,2700,3000,3990]))
    print('h100',' | '.join(' '.join('%.1f'%v for v in r) for r in R['h100']), 'rose %.2f'%R['rose'])
if __name__=='__main__':
    ref=load(sys.argv[1]); out,lag=align(ref,load(sys.argv[2])); print('lag',lag); show(analyse(ref,out))
