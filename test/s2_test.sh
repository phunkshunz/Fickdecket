#!/bin/sh
# Simulated Traktor Kontrol S2 MK1: loads two tracks with LOAD A/B, plays,
# syncs, filters and rides faders through fake HID reports, then checks the
# result and the lamp report. Needs `make host`. Usage: test/s2_test.sh [music dir]
set -e
MUSIC=${1:-/tmp/phknz-music}
[ -n "$(ls "$MUSIC" 2>/dev/null)" ] || { mkdir -p "$MUSIC"; python3 test/make_music.py "$MUSIC"; }
rm -rf build/s2td build/s2led.bin
S=$(python3 test/s2_script.py build/s2.png),11:mixstate
OD2_S2_LEDDUMP=build/s2led.bin OD2_TEST=1 OD2_RES=640x480 OD2_MUSIC="$MUSIC" OD2_DATA=build/s2td \
  OD2_WAIT_LIBRARY=1 OD2_SECONDS=14 OD2_SCRIPT="$S" SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy \
  ./build/decks4all.host > build/s2.log 2>&1
grep -q "state: A play 1 .* B play 1 keylock 1 sync 1 .* pfl 1" build/s2.log || { echo "FAIL: decks"; grep state: build/s2.log; exit 1; }
grep -q "vols: A 1.000 B 0.4" build/s2.log || { echo "FAIL: faders"; grep vols: build/s2.log; exit 1; }
grep -q "midi_fx -0.7" build/s2.log || { echo "FAIL: filter knob"; exit 1; }
[ "$(grep -c '^.*load: ' build/s2.log)" -ge 2 ] || { echo "FAIL: loading"; exit 1; }
grep -q "phknz: A reso 0.8[0-9] echo 0.6[0-9] div 0.50" build/s2.log || { echo "FAIL: FX knobs"; grep phknz: build/s2.log; exit 1; }
grep -q "rec: closed" build/s2.log && ls build/s2td/recordings/PHKNZ-*.wav >/dev/null || { echo "FAIL: REC"; exit 1; }
python3 - <<'PY'
d=open('build/s2led.bin','rb').read()[-63:]
assert d[0]==0x80, 'report id'
on=lambda off:d[off+1]
assert on(0x03)==0x1F and on(0x23)==0x1F, 'PLAY lamps'
assert on(0x24)==0x1F, 'SYNC B lamp'
assert on(0x20)==0x1F, 'PFL A lamp'
assert on(0x10)==0x1F, 'hot cue 1 A lamp'
print('lamps ok')
PY
echo "S2 test OK  (screenshot build/s2.png)"
