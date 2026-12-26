#!/bin/sh
# Asks for the address of a server and joins it only to watch
cd "$(dirname "$0")" || exit 1
text="Type the server IP and press Enter (empty = this PC):"
if [ -t 0 ]; then
    printf '%s ' "$text"
    read -r ip
elif command -v zenity >/dev/null; then
    ip=$(zenity --entry --title=NetGenius --text="$text") || exit 0
else
    echo "Open this file in a terminal"
    exit 1
fi
exec ./NetGenius -connect "${ip:-127.0.0.1}" -spectate
