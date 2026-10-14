#!/usr/bin/env bash
# Add the game to your application menu, with an icon (current user only).
#
#   ./scripts/linux/install-desktop-entry.sh
#
# The icon is the emblem from the title screen on a dark circle, so it is
# easy to see on light and dark themes. It needs ImageMagick ("magick").
# Run this again if you move the project folder.
set -euo pipefail

root="$(dirname "$(dirname "$(dirname "$(readlink -f "$0")")")")"
emblem="$root/resources/title/eu/back_1.png"
icons="$HOME/.local/share/icons/hicolor"
apps="$HOME/.local/share/applications"

command -v magick > /dev/null || { echo "ImageMagick (magick) is needed." >&2; exit 1; }
[ -f "$emblem" ] || { echo "Emblem not found: $emblem" >&2; exit 1; }

tmp="$(mktemp -d)"
trap 'rm -rf "$tmp"' EXIT

# 256 px master: a dark circle, then the emblem on top.
magick -size 256x256 xc:none -fill '#16161d' -draw 'circle 128,128 128,8' "$tmp/disc.png"
magick "$emblem" -trim +repage -resize 256x256 -background none \
    -gravity center -extent 256x256 "$tmp/emblem.png"
magick "$tmp/disc.png" "$tmp/emblem.png" -compose over -composite "$tmp/icon.png"

for size in 256 128 64 48 32; do
    mkdir -p "$icons/${size}x${size}/apps"
    magick "$tmp/icon.png" -resize "${size}x${size}" -strip \
        "$icons/${size}x${size}/apps/rinku-pzero.png"
done

mkdir -p "$apps"
cat > "$apps/rinku-pzero.desktop" <<DESKTOP
[Desktop Entry]
Type=Application
Name=Fatal Frame
GenericName=Survival horror game
Comment=Fatal Frame / Project Zero, native Linux port
Exec=$root/scripts/linux/fatal-frame.sh
Path=$root
Icon=rinku-pzero
Terminal=false
Categories=Game;
StartupWMClass=MikuPan
DESKTOP

command -v gtk-update-icon-cache > /dev/null && gtk-update-icon-cache -q -t "$icons" || true
command -v update-desktop-database > /dev/null && update-desktop-database -q "$apps" || true

echo "Installed: $apps/rinku-pzero.desktop"
