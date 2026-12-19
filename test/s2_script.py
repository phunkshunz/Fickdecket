# builds OD2_SCRIPT with fake S2 MK1 HID reports
import sys
r1=[0]*16; r1[0]=1
r2=[0]*52; r2[0]=2
def w(off,v): r2[off]=v&255; r2[off+1]=v>>8
for off in (0x0F,0x1F,0x11,0x25,0x27,0x21,0x23,0x29,0x09,0x19,0x31,0x2F): w(off,2048)
w(0x2B,4095); w(0x2D,4095)
steps=[]
def s1(t): steps.append(f"{t}:s2="+" ".join(f"{b:02X}" for b in r1))
def s2(t): steps.append(f"{t}:s2="+" ".join(f"{b:02X}" for b in r2))
def btn(t,off,mask):
    r1[off]|=mask; s1(t); r1[off]&=~mask; s1(t)
def browse(t,d):
    r2[0x02]=((((r2[0x02]>>4)+d)&15)<<4)|(r2[0x02]&15); s2(t)
s1(0); s2(0)
browse(1,1)            # opens browser
s2(1); browse(2,1)     # move
btn(3,0x0B,0x08)       # LOAD A
browse(4,1); browse(4,1); browse(4,1)
btn(5,0x0B,0x04)       # LOAD B
steps.append("6:wait=1500")   # let both tracks finish loading
btn(7,0x0D,0x10)       # PLAY A
btn(7,0x0C,0x10)       # PLAY B
btn(8,0x0C,0x40)       # SYNC B
btn(8,0x09,0x80)       # PFL A
btn(8,0x0D,0x08)       # hot cue 1 A (set)
w(0x09,600); s2(9)     # FX A knob left -> LPF (pickup from center)
w(0x27,1000); s2(9)    # A LOW eq down
w(0x2D,2000); s2(9)    # B volume fader down  (pickup from full)
for _ in range(10):
    r1[0x01]=(r1[0x01]+3)&255; s1(10)   # jog A nudge
btn(8,0x09,0x01)       # FX button 3 A = REC start
w(0x07,3500); s2(9)    # FX knob 2 A = resonance
w(0x05,2500); s2(9)    # FX knob 3 A = echo
btn(9,0x09,0x02)       # FX button 2 A = echo time -> 1/2
r1[0x0D]|=0x80; s1(12); btn(12,0x09,0x01); r1[0x0D]&=~0x80; s1(12)   # SHIFT + REC = stop
steps.append("11:phknz")
steps.append("11:state"); steps.append("11:vols"); steps.append("11:fxstate"); steps.append("11:eqstate"); steps.append("11:hclog")
steps.append(f"11.5:shot={sys.argv[1]}")
steps.append("12.5:phknz")
print(",".join(steps))
