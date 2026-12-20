import sys; sys.path.insert(0,'/home/user/outils')
from ana import *
import json, re, matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
M=json.load(open('mesures.json')); ref=load('C16.wav')
# harmoniques réelles
L=open('la.txt',encoding='utf-8').read().split('\n=== '); names=['hab1','v3a','v3','r3','r10','f100','f200','D1','D2','C']
HR={}
for nm,b in zip(names,L):
    if '[harmoniques]' in b:
        seg=[l for l in b.split('[harmoniques]')[1].split('\n')[1:4] if l[:1].isdigit()]; HR[nm]=[[float(v.replace(',','.')) for v in l.split('|')] for l in seg]
fig,ax=plt.subplots(2,2,figsize=(13,9))
lab={'v3':'5:1 (habituel)','r3':'3:1','r10':'10:1','f200':'10:1 + filtre 200 Hz','C':'5:1 + ATTACK SLOW'}
col={'v3':'C0','r3':'C1','r10':'C2','f200':'C4','C':'C3'}
RR={}
for n in lab:
    out,_=align(ref,load('p_%s.wav'%n)); R=analyse(ref,out); RR[n]=R
    st=np.array(M[n]['stat'],float); off=st[0,2]
    ax[0,0].plot(st[:,0],st[:,1]-off,'o',color=col[n],ms=4)
    s=np.array(R['stat']); ax[0,0].plot(s[:,0],s[:,0]+s[:,1]-s[0,1],'-',color=col[n],label=lab[n])
    if n in ('v3','r10','C'):
        t=np.array(M[n]['traj'],float); ax[0,1].plot(t[:,0],t[:,1]-t[0,1],'.',color=col[n],ms=3)
        tr=R['traj']; ax[0,1].plot(tr[:,0],tr[:,1]-tr[0,1],'-',color=col[n],label=lab[n])
ax[0,0].set(title='Courbe statique, sinus 1 kHz (points = ton LA500, traits = plugin)',xlabel='entrée (dBFS)',ylabel='sortie (dBFS)'); ax[0,0].legend(fontsize=8); ax[0,0].grid(alpha=.3)
ax[0,1].set(title='Salve de 2 s à -10 dBFS : réduction de gain (points = LA500)',xlabel='ms',ylabel='gain (dB)',xlim=(-50,3500)); ax[0,1].legend(fontsize=8); ax[0,1].grid(alpha=.3)
r=np.array(M['v3']['resp'],float); ax[1,0].semilogx(r[:,0],r[:,3],'k.',ms=3,label='LA500 (interface déduite)')
out,_=align(ref,load('p_v3.wav')); a=int(1.4*SR); b=int(9.6*SR)
X=np.fft.rfft(ref[a:b]); Y=np.fft.rfft(out[a:b]); f=np.fft.rfftfreq(b-a,1/SR); fc=np.geomspace(20,20000,200)
H=[db(np.median(np.abs(Y[(f>x*0.97)&(f<x*1.03)])/np.abs(X[(f>x*0.97)&(f<x*1.03)]))) for x in fc]
ax[1,0].semilogx(fc,H,'C0-',label='plugin'); ax[1,0].set(title='Réponse en fréquence à -30 dBFS',ylim=(-4,1),xlabel='Hz',ylabel='dB'); ax[1,0].legend(); ax[1,0].grid(alpha=.3,which='both')
x=np.arange(3); w=0.2
for k,(n,h,lbl) in enumerate([('v3',2,'H3, 5:1'),('C',1,'H2, ATTACK SLOW')]):
    real=[HR[n][i][3+h] for i in range(3)]; pl=[RR[n]['h100'][i][h] for i in range(3)]
    ax[1,1].bar(x+(2*k-1.5)*w,real,w,color=col[n],alpha=.5,label=lbl+' LA500'); ax[1,1].bar(x+(2*k-0.5)*w,pl,w,color=col[n],label=lbl+' plugin')
ax[1,1].set_xticks(x); ax[1,1].set_xticklabels(['-20 dBFS','-10 dBFS','-4 dBFS']); ax[1,1].set(title='Harmoniques d\'un sinus 100 Hz (dB sous le fondamental)',ylim=(-80,0)); ax[1,1].legend(fontsize=8); ax[1,1].grid(alpha=.3)
plt.tight_layout(); plt.savefig(sys.argv[1],dpi=110)
for n in RR: print(n,'rose %.2f'%RR[n]['rose'])
