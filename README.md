# NetGenius

**Online multiplayer for Commander Keen 1 to 6.** NetGenius is a fork of [Commander Genius](https://gitlab.com/Dringgstein/Commander-Genius) 3.6.4 that adds network play, Deathmatch and NetKeen-style weapons.

*[Leer en español](LEEME.md)*

## What you can do

- **Deathmatch** for up to 8 players, free for all or Red vs Blue, with 100 health, bombs, rapid and triple shots, double damage and shields.
- **CO-OP** for up to 4 players through the original episodes.
- **Local games** on one PC, in CO-OP or Deathmatch, with everyone's status on screen.
- **Spectate**: up to 4 more people can watch and wait in line to play.
- **Chat, scoreboard, nicknames, skins and votes** (map, next map, limits, kick).
- **Dedicated server** with map cycle, console, bans and automatic restart.

Keen Dreams has no multiplayer.

## What you need

1. Windows 10 or 11, 64-bit, or Linux (see [Linux](#linux-beta)).
2. The game data. **NetGenius does not include any Commander Keen game.**
   - Keen 1 and Keen 4 have free shareware versions.
   - Keen 2, 3, 5 and 6 are commercial: you need your own copy.

## Install

1. Download the NetGenius zip from the **Releases** page and extract all of it into one folder. Do not move `NetGenius.exe` out of it.
2. Open `NetGenius.exe` once and close it. This creates `Documents\NetGenius`.
3. Put each game in its own folder inside `Documents\NetGenius\games`, for example `Documents\NetGenius\games\keen1` and `Documents\NetGenius\games\keen4`.
4. Open NetGenius again. Your games appear in the list.

## Linux (beta)

You need a 64-bit PC (x86_64) with Ubuntu 22.04, Debian 12, or anything newer. Linux and Windows players can play together.

1. Download `NetGenius-1.0.2-linux.tar.gz` from the **Releases** page and extract it: `tar xzf NetGenius-1.0.2-linux.tar.gz`. It already has the libraries it needs.
2. Run `./NetGenius` once and close it. This creates the folder `NetGenius` in your home folder.
3. Put each game in its own folder inside `~/NetGenius/games`, for example `~/NetGenius/games/keen1`.

The rest of this guide is the same, with `.sh` files instead of `.bat` files: `./connect.sh`, `./spectate.sh`, `./host.sh` and `./startserver.sh`, which also works on a server without a screen. Run `./add-to-menu.sh` if you want NetGenius in your menu of programs.

On Linux, NetGenius tells you when there is a new version, but you download it yourself. The dedicated server does update by itself.

## Play online

**Join a game:** run `connect.bat`, type the IP address of the server and press Enter. If you have the same game as the server, it opens by itself. Use `spectate.bat` to join only to watch.

**Host and play:** run `host.bat`, open a game, choose **New Game**, the number of players, and then **CO-OP** or **DEATHMATCH**. Give the other players your IP address.

**Dedicated server:** edit `server.cfg` (it starts with Deathmatch on a game folder named `keen1`), then run `startserver.bat`. Type `HELP` in the console to see every command, and `QUIT` to close it.

**To play over the internet, the host must open UDP port 7777** in the router and allow NetGenius in the Windows firewall. Players who only join do not need to open anything.

**With a launcher:** [NukemNet](https://nukemnet.com/downloads) gives you a chat and a list of rooms, and starts the game for everyone. See [Play NetGenius with NukemNet](NUKEMNET.md). We recommend it for other retro games too.

### Online rooms

Click **Online rooms** in the game list to play without writing IP addresses.

- **Create a room:** you get a code such as `K7MN-4QRT`. Send it to your friends, then choose a game and start. Rooms begin **private**: only people with the code can enter. You can make yours **public** so it appears in the list.
- **Enter a room:** choose one from the list, or write the code.

| Connection | What it does |
|---|---|
| Automatic | Tries UPnP and a direct connection. If they do not work, it uses the relay |
| Direct | Lowest ping. You open UDP port 7777 by hand |
| UPnP | Lowest ping. Your router opens the port by itself, if it allows it |
| Relay | No open ports needed and players do not see your IP. The ping is higher |

Joining by IP works as before.

## Default keys

| Action | Key |
| --- | --- |
| Move | Arrow keys |
| Jump | Left Ctrl |
| Pogo | Left Alt |
| Fire | Space |
| Throw bomb (Deathmatch) | B |
| Chat / team chat | T / Y |
| Scoreboard | Tab |
| Join the game or watch | J |
| Free camera (spectators) | F |
| Menu | Esc |

Change them in **Configure**, in the main menu. Nickname and skin are in **Player Setup**. **Local Skins**, in the same menu, has the skins of players 2 to 8 for Deathmatch on one computer (Keen 4 to 6). **UP/DOWN VIEW** chooses whether Up and Down also move the view in Deathmatch. **35 FPS (DOS)** (Keen 4 to 6) and **23 FPS (DOS)** (Keen 1 to 3) draw the game with as few frames per second as the original in DOS: they only change what you see, never the speed or the other players.

## Server settings

These go in `server.cfg`, one per line. Most also work as launch options with a dash, for example `NetGenius.exe -server -game keen4 -mode dm -fraglimit 20`.

| Setting | Values | Meaning |
| --- | --- | --- |
| `port` | 7777 | UDP port (the `-port` launch option wins over this file) |
| `connection` | ip | `ip` = no room, as always. `auto`, `direct`, `upnp` or `relay` = open a room with a code |
| `public` | 0 | 1 = show the room in the public list |
| `roomname` | | Name of the room in the list |
| `mode` | `dm`, `coop` | Deathmatch or CO-OP |
| `game` | folder name | Folder inside `Documents\NetGenius\games` |
| `levels` | `1 2 3` | First level and map cycle (with commas as a launch option: `-levels 1,2,3`) |
| `players` | up to 8 (`dm`) or 4 (`coop`) | Player slots |
| `fraglimit` | 0 to 100 | Kills to win, 0 = no limit |
| `timelimit` | 0 to 60 | Minutes per round, 0 = no limit |
| `monsters` | 0, 1 | Monsters in Deathmatch |
| `suicide` | 0, 1 | Dying on your own costs a kill (down to -100) |
| `items` | `fast`, `normal`, `off` | Item respawn |
| `ammo` | 5, 10, 99 | Starting ammo |
| `shield` | 0, 2, 3, 5 | Seconds of protection after respawning (spikes and other traps still kill) |
| `lives` | 0, 1, 3, 5, 9 | Deathmatch lives, 0 = unlimited |
| `teams` | 0, 1 | Red vs Blue |
| `run` | 0, 1 | The RUN key (Left Shift): 0 = does nothing, 1 = works |
| `cooplives` | 1, 2, 3, 4, 5, 9 | Lives in CO-OP |
| `cheats` | 0, 1 | Allow cheats in CO-OP |
| `maxping` | milliseconds | Kick players above this ping, 0 = no limit |
| `maxspec` | 0 to 4 | Spectators allowed |
| `specchat` | 0, 1 | 0 = spectators only talk among themselves |
| `votes` | 0, 1 | Players can vote with `!vote` |
| `autoupdate` | 0, 1 | 1 = the dedicated server installs new versions by itself |

Players can type `!help` in the chat to see the votes available.

## FAQ

**My game does not appear in the list.**
Check that its files are directly inside `Documents\NetGenius\games\<name>`, not in another folder inside that one.

**It cannot connect to the server.**
Check the IP address, and that the host opened **UDP** (not TCP) port 7777 and allowed NetGenius in the firewall. If everyone is in the same house, use the local IP of the host, which usually starts with `192.168.`.

**"REJECTED BY SERVER".**
The message says why. Usually the server is full, or your NetGenius or game version is different. Everyone should use the same NetGenius release and the same version of the game (for Keen 3, use 1.31).

**Does the server send me the game if I don't have it?**
Only for Keen 1 and Keen 4 folders. Keen 2, 3, 5 and 6 are commercial and are never sent.

**Why can't I choose CO-OP on a NetKeen pack?**
Those maps were made only for Deathmatch.

**Can I save an online game?**
No. Saving and loading are turned off while you host or are connected. They work in CO-OP games played on one PC.

**Why does my name have a number, like PLAYER2?**
Someone on the server already uses that name.

**Is there lag?**
Your own Keen responds right away, but a high ping still affects fights. A server close to all the players helps the most.

**How do I know if there is a new version?**
You do not have to do anything: when you open NetGenius, it asks GitHub for the newest version, downloads it, installs it and opens again. Your games, your name and `server.cfg` stay as they are. Untick **Automatic updates** in the game list if you do not want this. If you join a server that has a newer NetGenius, yours updates and joins it again.

**Do servers update by themselves?**
Dedicated servers do, on Windows and Linux, since version 1.0.2. The server looks for a new version when it starts and every hour, downloads it while people play, and installs it when nobody is connected: it closes and opens again with the same `server.cfg`. Type `AUTOUPDATE OFF` in its console if you do not want this, and `AUTOUPDATE ON` to turn it on again. Your choice is saved in `server.cfg`. If you host with `host.bat`, NetGenius updates like for any other player.

**The server closed or something looks wrong. What do I send?**
Close the server first and then the other players. Report the game, the map, what you were doing, a screenshot and the file `Documents\NetGenius\NGLog.html`. Look through the log first: it can contain folder names from your PC.

**Windows says it does not recognize the program.**
NetGenius has no paid digital signature, so SmartScreen may warn you. Only run a copy downloaded from this repository.

## Building from source

NetGenius is built on Windows with [MSYS2](https://www.msys2.org/), in the UCRT64 terminal, using CMake, Ninja, SDL2 (with image, mixer and ttf), curl and ENet:

```
cmake -S . -B Build -G Ninja -DCMAKE_BUILD_TYPE=Release -DBUILD_COSMOS=OFF
cmake --build Build
```

The program is created in `Build/src/NetGenius.exe`.

The same commands work on Linux and create `Build/src/NetGenius`. `linux/package.py` puts the program and its libraries in one folder to share it.

## Credits and license

- NetGenius by **Noldor Ranzou**.
- Based on [Commander Genius](https://gitlab.com/Dringgstein/Commander-Genius) by Gerstrong and the Commander Genius team.
- Deathmatch weapons and items inspired by [NetKeen](https://keenwiki.shikadi.net/wiki/NetKeen) (2010-2013), by **Lemm** (Owen P.).
- Commander Keen was created by id Software. NetGenius is an unofficial fan project and is not affiliated with the owners of Commander Keen.

**NetKeen graphics inside NetGenius**

- The bomb, its explosion and the throwing poses of Keen 4 to 6, the laser of the turrets, and the pictures of the Deathmatch panel, come from NetKeen, by **Lemm** and **Ceilick**. The grey bomb of Keen 1 to 3 is NetGenius's own.
- The 11 extra characters of Keen 4 to 6 also come from NetKeen. **Ceilick** made its extra player sprites.

**NetKeen map packs** (not included in the program)

- **Ceilick**: nearly all of the maps, and testing.
- **Quillax**: extra levels in the Keen 4, Keen 6, Vorticons and Keen Dreams packs.
- **The Commander Keen IRC channel**: maps and testing.
- **Andy Durdin, Levellass, Mink** and others: reverse engineering and the tools used to make NetKeen. **Peter Matjeschk**: research on how Keen behaves.

The NetKeen graphics, maps and music belong to their authors. If you are one of them and want something changed or removed, please open an issue here.

The source code is distributed under the GNU General Public License version 2, the same as Commander Genius. See [COPYRIGHT](COPYRIGHT). That license covers the code, not the Commander Keen games or their graphics, music and names, nor the NetKeen graphics and maps.
