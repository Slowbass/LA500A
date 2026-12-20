import sys; sys.path.insert(0,'/home/user/outils')
from ana import *
ref=load(sys.argv[1]); out,lag=align(ref,load(sys.argv[2]))
a=int(1.4*SR); b=int(9.6*SR)
X=np.fft.rfft(ref[a:b]); Y=np.fft.rfft(out[a:b]); f=np.fft.rfftfreq(b-a,1/SR)
H=np.abs(Y)/(np.abs(X)+1e-12)
print(' '.join('%g:%.2f'%(fc,db(np.median(H[(f>fc*0.97)&(f<fc*1.03)]))) for fc in [20,30,50,100,200,1000,5000,10000,20000]))
