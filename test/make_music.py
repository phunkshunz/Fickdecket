# two synthetic techno loops for tests (128 and 126 BPM)
import sys, os, wave, numpy as np
out_dir = sys.argv[1]; sr = 44100
def track(bpm, name, secs=90, seed=1):
    rng = np.random.default_rng(seed); n = int(sr*secs); out = np.zeros(n); beat = 60/bpm
    t = np.arange(int(sr*.35))/sr
    kick = np.sin(2*np.pi*(45+120*np.exp(-t*30))*t)*np.exp(-t*7)
    hat = rng.standard_normal(int(sr*.05))*np.exp(-np.arange(int(sr*.05))/sr*80)*.25
    bt = np.arange(int(sr*beat/2))/sr; bass = np.sin(2*np.pi*55*bt)*np.exp(-bt*6)*.4
    i = 0
    while i*beat < secs-1:
        s = int(i*beat*sr); out[s:s+len(kick)] += kick[:n-s]
        h = int((i+.5)*beat*sr); out[h:h+len(hat)] += hat[:max(0, n-h)]; out[h:h+len(bass)] += bass[:max(0, n-h)]
        i += 1
    d = (np.stack([np.tanh(out*.9)*.8]*2, 1)*32767).astype('<i2')
    w = wave.open(os.path.join(out_dir, name), 'wb'); w.setnchannels(2); w.setsampwidth(2); w.setframerate(sr); w.writeframes(d.tobytes()); w.close()
track(128, 'Suburbs - Knegarungar.wav', seed=1)
track(126, 'JimPaa - Inside The Compressor.wav', seed=2)
