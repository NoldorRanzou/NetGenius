#!/bin/sh
# Starts the dedicated server (its settings are in server.cfg) and starts it
# again if it closes because of an error. QUIT in the console closes it for good.
# It works without a screen, for example on a rented server.
cd "$(dirname "$0")" || exit 1
trap 'exit 0' INT TERM
export NETGENIUS_RESTART=1   # the server may close with 75 after an update: we open it again

while true; do
    echo "[$(date '+%F %T')] Server starting" >> restarts.txt
    ./NetGenius -dedicated
    code=$?
    if [ $code -eq 0 ]; then break; fi
    if [ $code -eq 75 ]; then
        echo "[$(date '+%F %T')] Server updated" >> restarts.txt
        exec "$PWD/startserver.sh"   # this script may be new too
    fi
    echo "[$(date '+%F %T')] Server closed with error $code, restarting in 5 seconds" >> restarts.txt
    echo "The server closed because of an error ($code). Restarting in 5 seconds... (Ctrl + C to stop)"
    sleep 5
done
echo "[$(date '+%F %T')] Server closed with QUIT" >> restarts.txt
echo "Server closed with QUIT. It will not restart."
