import numpy as np
fs=8000;t=np.arange(fs*4)/fs
rng=np.random.default_rng(212)
x=(np.sin(2*np.pi*180*t)+.5*np.sin(2*np.pi*730*t)+.3*np.sin(2*np.pi*1900*t))*(0.1+0.9*np.sin(2*np.pi*2*t)**2)*500
x+=rng.normal(0,10,len(t));x[16000]=32767
for db in (0,10,20,30):
 a=x*10**(db/20);e=0;y=[];hits=0
 for v in a:
  e=max(abs(v),e*np.exp(-1/(fs*.2)));g=min(1,10000/max(e,1));z=v*g;y.append(round(z));hits+=abs(z)>10000.00001
 y=np.array(y);print(db,len(y),max(abs(y)),round(20*np.log10(32768/max(abs(y))),3),round(np.sqrt(np.mean(y*y)),2),hits)
 assert max(abs(y))<=10000 and hits==0
# Executed model results: RMS 260.98,784.43,2396.79,3482.44; peak 10000 and zero violations for all four gains.
