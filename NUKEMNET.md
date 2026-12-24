# Play NetGenius with NukemNet

*[Leer en español](NUKEMNET_ES.md)*

[NukemNet](https://nukemnet.com) is a free launcher, by aaBlueDragon, for playing classic games online. It has a chat, a list of open rooms, and starts the game for everyone in the room, so nobody has to type IP addresses.

**[Download NukemNet](https://nukemnet.com/downloads)**. NetGenius needs the Windows version.

**We recommend it for other retro games too.** It supports nearly 300 games, editions and demos, such as Duke Nukem 3D, Doom, Quake, Blood, Shadow Warrior, Heretic, Descent, Warcraft II, Command & Conquer and the original NetKeen. NukemNet does not replace your own copy of each game.

## Set it up (once)

Every player does this, not only the host.

1. Install NetGenius and put your Keen games in `Documents\NetGenius\games`, as the [README](README.md#install) explains. Check that NetGenius opens by itself first.
2. Download NukemNet and extract all of it into its own folder. Open it once and close it.
3. Copy `netgenius.js` into the `user\gamedefs` folder, inside the NukemNet folder. If `gamedefs` does not exist, create it. The file comes with NetGenius, in the `nukemnet` folder.
4. Open NukemNet and go to **Settings > Games**. Choose **NetGenius**, choose a version (**Deathmatch** or **CO-OP**) and select the folder that has `NetGenius.exe`. Do the same for the other version.

`netgenius.js` is a script that NukemNet runs. Only use the one that comes with NetGenius.

## Host a room

1. Click **Host game** and choose **NetGenius**.
2. Choose the version:
   - **Deathmatch**: 12 places, 8 players and 4 spectators.
   - **CO-OP**: 8 places, 4 players and 4 spectators.
3. In **Game Folder**, type the name of the folder inside `Documents\NetGenius\games`, for example `keen1` or `keen4`. The game then starts by itself. If you leave it empty, choose the game in NetGenius and start it with **New Game**.
4. Change the other options if you want, create the room and wait for the players.
5. Click **Start**.

## Join a room

1. Choose a NetGenius room in the list and join it.
2. Wait for the host to start. You can also come in after the match has started.

You need the same game folder as the host. If you do not have it, NetGenius can download Keen 1 and Keen 4 folders from the host. Keen 2, 3, 5 and 6 are commercial and are never sent.

## Options

| Option | Who | What it does |
| --- | --- | --- |
| Game Folder | Host | Game or map pack to play |
| Dedicated Server | Host | The host only runs the server and does not play. Fill in Game Folder |
| Votes | Host | Lets players vote with `!vote`. **Tick it if you want votes** |
| Max Ping | Host | Kicks players above this ping, 0 = no limit |
| Levels | Host, Deathmatch | First level and map cycle, for example `1,2,3` |
| Kills, Minutes | Host, Deathmatch | Limits of each round, 0 = no limit |
| Monsters, Suicide Penalty, Item Respawn, Start Ammo, Shield Time, Lives | Host, Deathmatch | The same as in [server settings](README.md#server-settings) |
| Teams | Host, Deathmatch | Red vs Blue |
| Team | Each player | Red or Blue. Only appears when the host ticks Teams |
| CO-OP Lives, Cheats | Host, CO-OP | Starting lives, and whether cheats are allowed |
| Spectator | Each player | Join only to watch. Press `J` in the game to ask for a turn |

If there are more people than players allowed, the first ones to connect play and the rest watch.

## Problems

**NetGenius is not in the list of games.** Check that `netgenius.js` is in `user\gamedefs`, not in another folder, and restart NukemNet.

**The other players cannot connect.** Allow NetGenius and NukemNet in the Windows firewall. In the room, the host can try the **STUN** or **relay** options of NukemNet. If that does not work, the host has to open UDP port 7777 in the router.

**"REJECTED BY SERVER".** Everyone must use the same version of NetGenius and the same game files.

**I chose CO-OP and it started in Deathmatch.** The NetKeen map packs only have Deathmatch maps.

NukemNet is a separate project with its own license and terms. For help with the launcher, see its [documentation](https://gitlab.com/aabluedragon/NukemNet/-/wikis/home).
