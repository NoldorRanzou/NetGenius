#!/bin/sh
# Adds NetGenius to the menu of programs of this user. Run it again if you move the folder
cd "$(dirname "$0")" || exit 1
menu="${XDG_DATA_HOME:-$HOME/.local/share}/applications"
mkdir -p "$menu" || exit 1
cat > "$menu/netgenius.desktop" <<EOF
[Desktop Entry]
Type=Application
Name=NetGenius
Comment=Online multiplayer for Commander Keen 1 to 6
Exec="$PWD/NetGenius"
Icon=$PWD/netgenius.png
Terminal=false
Categories=Game;ArcadeGame;
EOF
echo "Done: NetGenius is in your menu of programs."
