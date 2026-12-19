#!/bin/bash
# PHKNZ DJ pocket 9 -- one R36S, two decks, Traktor Kontrol S2 MK1 (or Launch Control MK1)
solo_root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd -P)" || exit 1
solo_dir="$solo_root/PHKNZ-DJ-pocket"
if [ ! -d "$solo_dir" ]; then
    echo "Missing folder $solo_dir. Extract both items next to each other." > "$solo_root/PHKNZ-DJ-pocket-error.txt"
    exit 1
fi
exec >"$solo_dir/log.txt" 2>&1 || exit 1
echo "PHKNZ DJ pocket 9 | $(date) | $(uname -m)"
echo "Location: $solo_dir"
getconf GNU_LIBC_VERSION || true
solo_bin="$solo_dir/decks4all.aarch64"
if [ ! -s "$solo_bin" ]; then echo "Missing binary: $solo_bin"; exit 1; fi
XDG_DATA_HOME=${XDG_DATA_HOME:-$HOME/.local/share}
for controlfolder in /opt/system/Tools/PortMaster /opt/tools/PortMaster "$XDG_DATA_HOME/PortMaster" "$solo_root/PortMaster" /roms/ports/PortMaster /roms2/ports/PortMaster; do
    [ -r "$controlfolder/control.txt" ] || continue
    echo "PortMaster: $controlfolder"
    source "$controlfolder/control.txt"
    [ ! -r "$controlfolder/mod_${CFW_NAME}.txt" ] || source "$controlfolder/mod_${CFW_NAME}.txt"
    if type get_controls >/dev/null 2>&1; then get_controls; fi
    break
done
GAMEDIR="$solo_dir"
BINARY=decks4all.aarch64
cd "$GAMEDIR" || exit 1
echo "CFW=$CFW_NAME $CFW_VERSION device=$DEVICE_NAME arch=$DEVICE_ARCH"
if [ -n "$sdl_controllerconfig" ]; then export SDL_GAMECONTROLLERCONFIG="$sdl_controllerconfig"; fi
if [ -f pad.conf ]; then set -a; source ./pad.conf; set +a; fi
export OD2_DATA="$GAMEDIR/data"
mkdir -p "$OD2_DATA" || exit 1
export OD2_RES=640x480 OD2_FULLSCREEN=1 OD2_DESKTOP=0
if [ -z "$OD2_MUSIC" ]; then
    for folder in "$solo_root/../music" "$GAMEDIR/music" /roms2/music /roms/music; do
        [ -d "$folder" ] || continue
        if [ -n "$(find "$folder" -type f ! -name '._*' \( -iname '*.wav' -o -iname '*.mp3' -o -iname '*.flac' -o -iname '*.m4a' -o -iname '*.aif*' -o -iname '*.ogg' \) -print -quit)" ]; then
            OD2_MUSIC="$(cd "$folder" && pwd -P)"; break
        fi
    done
fi
export OD2_MUSIC="${OD2_MUSIC:-$GAMEDIR/music}"
echo "Music: $OD2_MUSIC"
chmod +x "$solo_bin" 2>/dev/null || true
if type pm_platform_helper >/dev/null 2>&1; then pm_platform_helper "$solo_bin"; fi
# Use firmware SDL when it supplies all imported functions. Override in pad.conf.
if [ -z "$SOLO_SDL" ]; then
    SOLO_SDL=bundled
    if command -v ldd >/dev/null; then
        check="$(ldd -r "$solo_bin" 2>&1)"
        echo "$check"
        if [[ "$check" == *libSDL2* && "$check" != *"not found"* && "$check" != *"undefined symbol"* ]]; then SOLO_SDL=system; fi
    fi
fi
echo "SDL=$SOLO_SDL video=$SDL_VIDEODRIVER audio=$SDL_AUDIODRIVER"
if [ "$SOLO_SDL" = bundled ]; then
    export LD_LIBRARY_PATH="$GAMEDIR/libs${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
fi
# Only touch a dedicated boolean speaker switch. Never mute Master or PCM.
speaker_restore() {
    if [ -n "${speaker_ctl:-}" ]; then
        amixer -c "$speaker_card" cset "$speaker_ctl" "$speaker_old" || echo "Speaker restore failed"
    fi
}
unset speaker_ctl
speaker_card="${PHKNZ_CARD:-0}"
if grep -qx 'speaker_off = 1' "$OD2_DATA/settings.conf" 2>/dev/null; then
    export PHKNZ_SPEAKER=unavailable
    for name in "Speaker Playback Switch" "Speaker Switch" "SPK Playback Switch" "SPK Switch" "Speaker" "SPK"; do
        ctl="name='$name'"
        info=$(LC_ALL=C amixer -c "$speaker_card" cget "$ctl" 2>/dev/null) || continue
        [[ "$info" == *type=BOOLEAN* ]] || continue
        speaker_old=$(echo "$info" | sed -n 's/^ *: values=//p')
        [[ "$speaker_old" =~ ^(on|off)(,(on|off))*$ ]] || continue
        if amixer -c "$speaker_card" cset "$ctl" off; then
            speaker_ctl="$ctl"
            true  # restored by the EXIT trap below
            export PHKNZ_SPEAKER=muted
            break
        fi
    done
    echo "PHKNZ speaker $PHKNZ_SPEAKER"
fi
# Traktor Kontrol S2 MK1 (17cc:1101): the app reads its knobs and lights its
# lamps through /dev/hidrawN, which is root-only on ArkOS. Open the S2's node
# (only that one) now and whenever it is plugged in while the app runs.
s2_allow() {
    for u in /sys/class/hidraw/hidraw*/device/uevent; do
        [ -r "$u" ] || continue
        grep -qi 'HID_ID=0003:000017CC:00001101' "$u" || continue
        node="/dev/$(basename "$(dirname "$(dirname "$u")")")"
        [ -r "$node" ] && [ -w "$node" ] && continue
        if [ -n "$ESUDO" ]; then $ESUDO chmod 666 "$node"; elif [ "$(id -u)" = 0 ]; then chmod 666 "$node"; else sudo -n chmod 666 "$node"; fi \
            && echo "S2: $node opened for the app" || echo "S2: could not open $node (no root)"
    done
}
# ---- master / slave over one USB cable -------------------------------------
# PHKNZ_ROLE=slave turns this console's OTG port into a USB network card
# (10.66.0.2) plugged into the master; PHKNZ_ROLE=master gives the network the
# slave brings up on its side 10.66.0.1. The app then finds the other console by
# itself. If the kernel has no USB device mode (no UDC) the slave says so in
# log.txt; WiFi (a USB WiFi stick per console) works the same way instead.
as_root() { if [ -n "$ESUDO" ]; then $ESUDO "$@"; elif [ "$(id -u)" = 0 ]; then "$@"; else sudo -n "$@"; fi; }
net_up() {   # interface address
    as_root ip link set "$1" up 2>/dev/null || as_root ifconfig "$1" up
    as_root ip addr add "$2/24" dev "$1" 2>/dev/null || as_root ifconfig "$1" "$2" netmask 255.255.255.0
    # broadcasts need a route; only add one when there is no other network
    ip route 2>/dev/null | grep -q '^default' || as_root ip route add 255.255.255.255 dev "$1" 2>/dev/null
}
usb_net_slave() {
    udc=$(ls /sys/class/udc 2>/dev/null | head -n1)
    if [ -z "$udc" ]; then echo "USB-NET: no UDC (USB device mode) in this kernel -- use WiFi instead"; return 1; fi
    g=/sys/kernel/config/usb_gadget/phknz
    as_root sh -c "
        [ -d /sys/kernel/config/usb_gadget ] || { mount -t configfs none /sys/kernel/config 2>/dev/null; modprobe libcomposite 2>/dev/null; }
        modprobe usb_f_ecm 2>/dev/null
        if [ ! -d $g ]; then
            mkdir -p $g && cd $g || exit 1
            echo 0x1d6b > idVendor; echo 0x0104 > idProduct
            mkdir -p strings/0x409; echo PHKNZ > strings/0x409/manufacturer; echo 'PHKNZ DJ pocket slave' > strings/0x409/product
            mkdir -p configs/c.1 functions/ecm.usb0 && ln -s $g/functions/ecm.usb0 configs/c.1/
        fi
        echo $udc > $g/UDC
    " && echo "USB-NET: slave gadget on $udc" || { echo "USB-NET: gadget setup failed"; return 1; }
    sleep 1
    ifc=$(cat $g/functions/ecm.usb0/ifname 2>/dev/null); ifc=${ifc:-usb0}
    net_up "$ifc" 10.66.0.2 && echo "USB-NET: $ifc = 10.66.0.2"
}
usb_net_slave_off() { [ -d /sys/kernel/config/usb_gadget/phknz ] && as_root sh -c 'echo "" > /sys/kernel/config/usb_gadget/phknz/UDC' 2>/dev/null; }
usb_net_master() {   # the slave shows up here as a cdc_ether / rndis network card
    for n in /sys/class/net/*; do
        drv=$(basename "$(readlink "$n/device/driver" 2>/dev/null)" 2>/dev/null)
        case "$drv" in cdc_ether|cdc_ncm|rndis_host|cdc_eem) ;; *) continue ;; esac
        ifc=$(basename "$n")
        ip addr show "$ifc" 2>/dev/null | grep -q 10.66.0.1 && continue
        net_up "$ifc" 10.66.0.1 && echo "USB-NET: master $ifc = 10.66.0.1"
    done
}
case "$(echo "${PHKNZ_ROLE:-}" | tr 'A-Z' 'a-z')" in
    slave|slav|b) usb_net_slave ;;
    master|a) usb_net_master ;;
esac

s2_allow
( while sleep 2; do s2_allow
    case "$(echo "${PHKNZ_ROLE:-}" | tr 'A-Z' 'a-z')" in master|a) usb_net_master ;; esac
  done ) >/dev/null 2>&1 &
s2_watch=$!
trap 'kill $s2_watch 2>/dev/null; usb_net_slave_off; speaker_restore 2>/dev/null' EXIT
# Crash guard: if the app dies (anything but a normal quit), start it again at
# once. It reopens the same tracks at the same place and tempo (data/session.txt).
# At most 5 restarts within two minutes, so a broken card can't loop forever.
run_app() {
    if [ -x "$solo_bin" ]; then "$solo_bin"
    elif [ -x /lib/ld-linux-aarch64.so.1 ]; then /lib/ld-linux-aarch64.so.1 "$solo_bin"
    else echo "No executable permission or ARM64 loader"; return 126; fi
}
restarts=0; window=$(date +%s)
while :; do
    run_app; status=$?
    [ "$status" -eq 0 ] || [ "$status" -eq 126 ] && break
    now=$(date +%s)
    if [ $((now - window)) -gt 120 ]; then restarts=0; window=$now; fi
    restarts=$((restarts + 1))
    [ "$restarts" -gt 5 ] && { echo "PHKNZ DJ pocket: crashed $restarts times in two minutes, giving up"; break; }
    echo "PHKNZ DJ pocket: crashed (exit $status) -- restart $restarts"
    sleep 1
done
kill $s2_watch 2>/dev/null
echo "PHKNZ DJ pocket exit=$status"
if type pm_finish >/dev/null 2>&1; then pm_finish; fi
exit "$status"
