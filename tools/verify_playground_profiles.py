#!/usr/bin/env python3
"""Final Windows/native audition gate: all live latency profiles, actual PDC and protected references."""
import argparse,csv,hashlib,math,os,pathlib,re,subprocess,tempfile
from score_playground import read,analyze
import numpy as np

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--exe',type=pathlib.Path,required=True)
    p.add_argument('--source',type=pathlib.Path,required=True)
    p.add_argument('--out',type=pathlib.Path,required=True)
    args=p.parse_args();exe=args.exe.resolve();source=args.source.resolve()
    fs,dry=read(source);rows=[];contexts={}
    env={k:v for k,v in os.environ.items() if not k.startswith('SKELLY_PLAYGROUND_')}
    with tempfile.TemporaryDirectory() as tmp:
        path=pathlib.Path(tmp)/'render.wav'
        def render(profile,mode,speed,final):
            e=dict(env,SKELLY_PLAYGROUND_MODE=str(mode),SKELLY_PLAYGROUND_LATENCY_PROFILE=str(profile))
            if final:e.update(SKELLY_PLAYGROUND_LISTENING_PROMOTION='1',SKELLY_PLAYGROUND_MEASURED_GRAIN='1',SKELLY_PLAYGROUND_FINAL_POLICY='1')
            log=subprocess.check_output([str(exe),str(source),str(path),str(speed),'100','100','0','0','2773'],env=e,text=True)
            def field(name):
                match=re.search(r'\b'+name+r'=([0-9.eE+-]+)',log)
                if not match:raise RuntimeError('Missing '+name+': '+log)
                return float(match[1])
            native,pdc=int(field('native_samples')),int(field('common_samples'))
            target=math.floor(fs*(0.,1.,2.5,5.)[profile-1]/1000.+.5)
            assert pdc==max(native,target) and pdc>0 and pdc<=math.ceil(fs*.005),('PDC',profile,mode,pdc,native)
            assert field('over_full_scale')==0 and field('p99_ms')<.8*128/fs*1000.,('headroom or deadline',profile,mode,speed)
            sha=hashlib.sha256(path.read_bytes()).hexdigest()
            rate,x=read(path);assert rate==fs and x.shape==dry.shape
            if pdc not in contexts:
                dr,de,df=analyze(dry[:-pdc],fs);contexts[pdc]=dr,de,(dr>max(.002,dr.max()*.05))&np.isfinite(df)
            dr,de,voiced=contexts[pdc];r,ev,f0=analyze(x[pdc:],fs);n=min(len(r),len(dr));v=voiced[:n];ok=v&np.isfinite(f0[:n]);assert ok.any()
            midi=69+12*np.log2(f0[:n][ok]/440);pcs=np.array([i for i in range(12) if 2773&(1<<i)]);delta=midi[:,None]-pcs[None,:];ce=np.min(np.abs(delta-12*np.round(delta/12)),axis=1)*100;level=20*np.log10(np.maximum(r[:n],1e-8)/np.maximum(dr[:n],1e-8))
            return dict(profile=profile,mode=mode,retune_ms=speed,pdc_samples=pdc,native_samples=native,pdc_ms=1000*pdc/fs,pitch_cents=float(np.median(ce)),pitch_p90_cents=float(np.percentile(ce,90)),envelope_db=float(np.median(np.mean(abs(ev[:n]-de[:n]),axis=1)[v])),level_db=float(np.median(abs(level[v]))),coverage=float(ok.sum()/v.sum()),p99_ms=field('p99_ms'),sha256=sha)
        for profile in (1,2,3,4):
            for mode in (2,3,4,6):
                for speed in (0,10,25,100):
                    row=render(profile,mode,speed,True)
                    if mode in (3,4):
                        reference=render(profile,mode,speed,False)
                        assert row['sha256']==reference['sha256'],('protected engine changed',profile,mode,speed)
                    rows.append(row);print('PROFILE_VERIFIED',profile,mode,speed,row['pdc_samples'],flush=True)
        retired=dict(env,SKELLY_PLAYGROUND_MODE='2',SKELLY_PLAYGROUND_LATENCY_PROFILE='5')
        result=subprocess.run([str(exe),str(source),str(path),'10','100','100','0','0','2773'],env=retired,capture_output=True,text=True)
        assert result.returncode!=0,'retired latency selectable in renderer'
    args.out.parent.mkdir(parents=True,exist_ok=True)
    with args.out.open('w',newline='',encoding='utf-8') as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0]));w.writeheader();w.writerows(rows)
    print('ALL_LIVE_PROFILES_VERIFIED',len(rows),'32 protected reference pairs')

if __name__=='__main__':main()
