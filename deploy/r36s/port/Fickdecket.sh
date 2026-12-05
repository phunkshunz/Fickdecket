#!/bin/bash
# FICKDECKET — FreeDJ-3000 (OpenDeck) on an R36S / RK3326 handheld via PortMaster.
XDG_DATA_HOME=${XDG_DATA_HOME:-$HOME/.local/share}
if [ -d "/opt/system/Tools/PortMaster/" ]; then
  controlfolder="/opt/system/Tools/PortMaster"
elif [ -d "/opt/tools/PortMaster/" ]; then
  controlfolder="/opt/tools/PortMaster"
elif [ -d "$XDG_DATA_HOME/PortMaster/" ]; then
  controlfolder="$XDG_DATA_HOME/PortMaster"
else
  controlfolder="/roms/ports/PortMaster"
fi
source "$controlfolder/control.txt"
[ -f "${controlfolder}/mod_${CFW_NAME}.txt" ] && source "${controlfolder}/mod_${CFW_NAME}.txt"
get_controls

GAMEDIR="/$directory/ports/fickdecket"
cd "$GAMEDIR" || exit 1
> "$GAMEDIR/log.txt" && exec > >(tee "$GAMEDIR/log.txt") 2>&1

export HOME="$GAMEDIR/home"; mkdir -p "$HOME"
export LD_LIBRARY_PATH="$GAMEDIR/libs.${DEVICE_ARCH}:$LD_LIBRARY_PATH"
export SDL_GAMECONTROLLERCONFIG="$sdl_controllerconfig"

# OpenDeck settings for a 640x480 KMSDRM handheld
export OPENDECK_RENDERER=sdl          # SDL2 backend (no wgpu/Vulkan on RK3326)
export OPENDECK_SKIN=cdj3000
export OPENDECK_FULLSCREEN=1
export OPENDECK_HIDE_CURSOR=1
export OPENDECK_IDLE_FPS=20
# Music: every folder inside these becomes a "USB" source in BROWSE.
# TF2 card on ArkOS is /roms2, TF1 is /roms. Put tracks in .../music/<any folder>/
mkdir -p /roms/music/TF1 2>/dev/null
export OPENDECK_MEDIA_DIRS="/roms2/music:/roms/music"

$GPTOKEYB "opendeck" -c "$GAMEDIR/fickdecket.gptk" &
pm_platform_helper "$GAMEDIR/opendeck" 2>/dev/null
./opendeck --screen-only

pm_finish 2>/dev/null
