#!/bin/bash
# PHKNZ DJ pocket -- Skicka till pocket
# Dubbelklicka. Välj en eller flera spellistor (.m3u / .m3u8, t.ex. exporterade
# från Traktor: högerklick på spellistan -> Export Playlist -> M3U).
# Låtarna som saknas kopieras till music/Pocket på R36S, och spellistan hamnar
# under PLAYLISTS i PHKNZ DJ pocket. Fungerar med kortet i Macen (SD-platsen)
# eller med konsolen ansluten via nätverket (Finder -> Cmd+K -> smb://IP).
# Bara inbyggda Mac-verktyg: bash, osascript, perl, cp.
set -u
say_box() { echo "$1"; [ -n "${PHKNZ_TEST:-}" ] || osascript -e "display dialog \"$1\" buttons {\"OK\"} default button 1 with title \"Skicka till pocket\"" >/dev/null 2>&1; }
VOLS="${PHKNZ_VOLUMES:-/Volumes}"

# 1. find the console: a mounted volume with ports/PHKNZ-DJ-pocket
PORTS_VOL=""; PORTS_DIR=""
for v in "$VOLS"/*; do
    [ -d "$v/ports/PHKNZ-DJ-pocket" ] && { PORTS_VOL="$v"; PORTS_DIR="$v/ports/PHKNZ-DJ-pocket"; break; }
    [ -d "$v/PHKNZ-DJ-pocket" ] && { PORTS_DIR="$v/PHKNZ-DJ-pocket"; break; }      # a share that is the ports folder itself
done
if [ -z "$PORTS_DIR" ]; then
    say_box "Hittar inte R36S. Sätt kortet i Macen, eller anslut konsolen via nätverket (Finder -> Cmd+K -> smb://IP-ADRESSEN), och försök igen."
    exit 1
fi
PL_DIR="$PORTS_DIR/data/playlists"

# music: a volume with a music folder (the second card wins if both have one)
MUSIC=""
for v in "$VOLS"/*; do
    [ -d "$v/music" ] || continue
    if [ -z "$MUSIC" ] || [ ! -d "$v/ports" ]; then MUSIC="$v/music"; fi
done
if [ -z "$MUSIC" ]; then
    [ -n "$PORTS_VOL" ] || { say_box "Hittar ingen music-mapp. Anslut kortets roms-del (smb://IP-ADRESSEN/roms) och försök igen."; exit 1; }
    MUSIC="$PORTS_VOL/music"
fi
DEST="$MUSIC/Pocket"
mkdir -p "$DEST" "$PL_DIR" || { say_box "Kan inte skriva på kortet ($DEST)."; exit 1; }

# 2. pick playlists
LISTS="${PHKNZ_LISTS:-}"
[ -n "$LISTS" ] || LISTS=$(osascript <<'OSA' 2>/dev/null
set picked to choose file with prompt "Välj spellistor (.m3u / .m3u8)" with multiple selections allowed
set out to ""
repeat with f in picked
    set out to out & POSIX path of f & linefeed
end repeat
return out
OSA
)
[ -n "$LISTS" ] || exit 0

decode() { perl -MURI::Escape -e 'my $s=shift; $s=~s{^file://(localhost)?}{}; print uri_unescape($s)' "$1" 2>/dev/null \
           || perl -e 'my $s=shift; $s=~s{^file://(localhost)?}{}; $s=~s/%([0-9A-Fa-f]{2})/chr(hex($1))/ge; print $s' "$1"; }

copied=0; skipped=0; missing=0; lists=0
while IFS= read -r list; do
    [ -n "$list" ] || continue
    name=$(basename "$list"); name="${name%.*}"
    base=$(dirname "$list")
    out="$PL_DIR/$name.m3u8.tmp"
    printf '#EXTM3U\n' > "$out"
    while IFS= read -r line || [ -n "$line" ]; do
        line="${line%$'\r'}"; line="${line#$'\xEF\xBB\xBF'}"
        case "$line" in ''|'#'*) continue ;; esac
        src=$(decode "$line")
        case "$src" in /*) ;; *) src="$base/$src" ;; esac
        if [ ! -f "$src" ]; then echo "saknas: $src"; missing=$((missing+1)); continue; fi
        file=$(basename "$src"); target="$DEST/$file"
        if [ -f "$target" ] && [ "$(wc -c < "$target")" = "$(wc -c < "$src")" ]; then
            skipped=$((skipped+1))
        else
            if [ -f "$target" ]; then file="${file%.*}_2.${file##*.}"; target="$DEST/$file"; fi
            echo "kopierar: $file"
            cp -p "$src" "$target" && copied=$((copied+1))
        fi
        printf '/Pocket/%s\n' "$file" >> "$out"         # the app finds it under its music folder
    done < "$list"
    mv -f "$out" "$PL_DIR/$name.m3u8"; lists=$((lists+1))
done <<< "$LISTS"
sync

msg="Klart! $lists spellista/or skickade. $copied låtar kopierade, $skipped fanns redan"
[ "$missing" -gt 0 ] && msg="$msg, $missing hittades inte på Macen"
msg="$msg. Starta om PHKNZ DJ pocket. Tips: kör ANALYSERA ALLT i låtlistans meny."
say_box "$msg"
