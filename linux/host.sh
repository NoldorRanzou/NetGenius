#!/bin/sh
# Hosts a game and plays in it
cd "$(dirname "$0")" || exit 1
exec ./NetGenius -server
