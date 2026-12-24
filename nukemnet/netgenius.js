// NetGenius: online multiplayer fork of Commander Genius (Commander Keen 1 to 6).
// The game folder decides the episode: Keen 1-3 (Vorticons) and Keen 4-6 (Galaxy) use the same options.
// Put this file in NukemNet's "user/gamedefs" folder.
// One game entry, "NetGenius", with two versions to pick in the room:
//   - Deathmatch: 12 seats in the room = 8 players + 4 spectators
//   - CO-OP:       8 seats in the room = 4 players + 4 spectators
// Who plays: the first ones whose game connects to the server. The rest watch as spectators.
// Ticking "Spectator" (each player, in the room's left panel) always joins to watch.
// The host runs NetGenius.exe -server (it also plays) or -dedicated; everyone else connects with -connect.
// Room options become the same launch arguments as server.cfg (-fraglimit, -items, -lives...).
module.exports = function () {

    const multi = ['multiplayer'];
    const multiAndSingle = ['multiplayer', 'singleplayer'];

    // Same cleaning the game does: only letters and numbers, max 12
    const playerName = c => (String(c.MyName || 'PLAYER').replace(/[^A-Za-z0-9]/g, '').slice(0, 12) || 'PLAYER');
    // Folder names and level lists: only safe characters
    const cleanFolder = v => String(v || '').replace(/[^A-Za-z0-9_\-]/g, '');
    const cleanLevels = v => String(v || '').replace(/[^0-9,]/g, '').replace(/,+/g, ',').replace(/^,|,$/g, '');
    // "Dedicated Server" ticked in the room?
    const isDedicated = c => !!(c?.GameRoom?.Params?.dedicated?.length) || c?.ParamEl?.dedicated === true;

    // Options both versions have
    // gameSeats = how many Keens the game has (8 Deathmatch, 4 CO-OP).
    // The room can have more people (spectators), but -players never goes above gameSeats.
    function commonParams(gameSeats) {
        return {
            name: {order: -150, modeSupport: multiAndSingle, type: 'static', for: 'private',
                value: c => ['-name', playerName(c)]},

            // Host: start the server on the room's port. Normal = the host also plays (-server);
            // Dedicated Server ticked = only the server, the host does not play (-dedicated).
            // Seats = the room's Max Players (at most gameSeats), so players can still come in with Join Game.
            server: {order: -100, modeSupport: multi, type: 'static', for: 'host-only-private',
                value: c => [isDedicated(c) ? '-dedicated' : '-server', '-port', String(c.GameRoom.MyPort),
                             '-players', String(Math.min(gameSeats, Math.max(2, c.GameRoom?.MaxPlayers || c.GameRoom?.NumberOfPlayers || gameSeats)))]},

            // Each player decides in the room's left panel: ticked = joins to watch, without a Keen
            spectate: {order: -130, modeSupport: multi, type: 'boolean', for: 'participant', label: 'Spectator',
                description: 'Join to watch only (press J in the game to get in line to play). The host should use Dedicated Server instead',
                value: ['-spectate']},

            dedicated: {order: -90, modeSupport: multi, type: 'boolean', for: 'host-only-shared', label: 'Dedicated Server',
                description: 'The host only runs the server and does not play (its console opens). Players come in with Join Game, also after the match started',
                value: ['-nn-dedicated']},  // Only a mark for "server" above; the game ignores unknown arguments

            game: {order: 10, modeSupport: multi, type: 'text', for: 'host-only-shared', label: 'Game Folder', optional: true,
                description: 'Folder name inside "Documents/NetGenius/games": any Keen 1 to 6 (for example keen1_dm, keen4, keen5). With it the game starts by itself; empty = the host uses the menu',
                props: {placeholder: 'e.g. keen4'},
                value: c => cleanFolder(c.value) ? ['-game', cleanFolder(c.value)] : []},

            maxping: {order: 40, modeSupport: multi, type: 'numrange', min: 0, max: 1000, delta: 50, for: 'host-only-shared',
                label: 'Max Ping', description: 'Kick players whose ping stays above this (0 = no limit)', optional: true,
                value: c => ['-maxping', String(c.value)]},

            votes: {order: 41, modeSupport: multi, type: 'boolean', for: 'host-only-shared', addFalse: true,
                label: 'Votes', description: 'Players can vote the map, next map, limits and kicks (!vote)',
                value: c => ['-votes', c.value ? '1' : '0']},

            // Clients: connect to the host through the room's address and port
            connect: {order: 100, modeSupport: multi, type: 'static', for: 'client-only-private',
                value: c => ['-port', String(c.GameRoom.DestPort), '-connect', c.GameRoom.DestIp]},
        };
    }

    // Deathmatch-only options
    const dmParams = {
        mode: {order: 11, modeSupport: multi, type: 'static', for: 'host-only-private', value: ['-mode', 'dm']},
        // Each player picks it in the room's left panel; it only shows up when the host ticks Teams
        team: {order: -140, modeSupport: multi, type: 'choice', for: 'participant', label: 'Team', optional: false,
            description: 'Your team (Teams is on)',
            value: c => ['-team', c.value],
            choices: [{label: 'Red', value: 'red'}, {label: 'Blue', value: 'blue'}],
            dependsOn: {params: 'teams', show: c => !!c?.ParamEl?.teams}},
        levels: {order: 12, modeSupport: multi, type: 'text', for: 'host-only-shared', label: 'Levels', optional: true,
            description: 'First level and map cycle, separated by commas (for example 17,20,21). Use levels that exist in that folder',
            props: {placeholder: 'e.g. 17,20,21'},
            value: c => cleanLevels(c.value) ? ['-levels', cleanLevels(c.value)] : []},
        fraglimit: {order: 20, modeSupport: multi, type: 'numrange', min: 0, max: 100, delta: 1, for: 'host-only-shared',
            label: 'Kills', description: 'Kills to win a round (0 = no limit)', optional: true,
            value: c => ['-fraglimit', String(c.value)]},
        timelimit: {order: 21, modeSupport: multi, type: 'numrange', min: 0, max: 60, delta: 1, for: 'host-only-shared',
            label: 'Minutes', description: 'Round time (0 = no limit)', optional: true,
            value: c => ['-timelimit', String(c.value)]},
        monsters: {order: 22, modeSupport: multi, type: 'boolean', for: 'host-only-shared', addFalse: true,
            label: 'Monsters', value: c => ['-monsters', c.value ? '1' : '0']},
        suicide: {order: 23, modeSupport: multi, type: 'boolean', for: 'host-only-shared', addFalse: true,
            label: 'Suicide Penalty', description: 'Dying without another player\'s shot costs 1 kill',
            value: c => ['-suicide', c.value ? '1' : '0']},
        items: {order: 24, modeSupport: multi, type: 'choice', for: 'host-only-shared', label: 'Item Respawn', optional: true,
            value: c => ['-items', c.value],
            choices: [{label: 'Fast', value: 'fast'}, {label: 'Normal', value: 'normal'}, {label: 'Off', value: 'off'}]},
        ammo: {order: 25, modeSupport: multi, type: 'choice', for: 'host-only-shared', label: 'Start Ammo', optional: true,
            value: c => ['-ammo', c.value],
            choices: ['5', '10', '99'].map(v => ({label: v, value: v}))},
        shield: {order: 26, modeSupport: multi, type: 'choice', for: 'host-only-shared', label: 'Shield Time', optional: true,
            description: 'Seconds of protection after coming back',
            value: c => ['-shield', c.value],
            choices: ['0', '2', '3', '5'].map(v => ({label: v + ' s', value: v}))},
        lives: {order: 27, modeSupport: multi, type: 'choice', for: 'host-only-shared', label: 'Lives', optional: true,
            value: c => ['-lives', c.value],
            choices: [{label: 'Off (infinite)', value: '0'}, ...['1', '3', '5', '9'].map(v => ({label: v, value: v}))]},
        teams: {order: 28, modeSupport: multi, type: 'boolean', for: 'host-only-shared', addFalse: true,
            label: 'Teams', description: 'Red vs Blue', value: c => ['-teams', c.value ? '1' : '0']},
    };

    // CO-OP-only options
    const coopParams = {
        mode: {order: 11, modeSupport: multi, type: 'static', for: 'host-only-private', value: ['-mode', 'coop']},
        cooplives: {order: 29, modeSupport: multi, type: 'choice', for: 'host-only-shared', label: 'CO-OP Lives', optional: true,
            value: c => ['-cooplives', c.value],
            choices: ['1', '2', '3', '4', '5', '9'].map(v => ({label: v, value: v}))},
        cheats: {order: 30, modeSupport: multi, type: 'boolean', for: 'host-only-shared', addFalse: true,
            label: 'Cheats', description: 'Allow F10 and the cheat codes in CO-OP (each player has their own)',
            value: c => ['-cheats', c.value ? '1' : '0']},
    };

    // roomSeats = people in the room (players + spectators); gameSeats = Keens in the game
    function makeExec(label, roomSeats, gameSeats, modeParams) {
        return {
            name: label,
            maxPlayers: roomSeats,
            midGameJoin: true,
            networking: {modes: ['cs'], udpPort: {port: 7777}},
            files: {
                main: {path: 'NetGenius.exe'},
            },
            runnables: {
                multiplayer: {file: 'main', waitForListenPortOnProto: 'udp'},
                singleplayer: {file: 'main'},
                settings: {file: 'main'},
            },
            parameters: {...commonParams(gameSeats), ...modeParams},
            // Shown to the host in the room when the game is launched without a Game Folder
            hostInfoOnLaunch: async c => {
                const params = c?.GameRoom?.Params;
                if (!params || (params.game && params.game.length))
                    return null;  // Game Folder given (or nothing to check): no warning
                if (isDedicated(c))
                    return 'WARNING: Dedicated Server without Game Folder. The server only starts by itself if its server.cfg has a "game" line; otherwise nobody can start the match. Fill in Game Folder and start again.';
                return 'No Game Folder: choose the game in NetGenius and start it from New Game (the room settings are already in the menu). There is no automatic map cycle without Game Folder.';
            },
            tips: {html: 'Point NukemNet to the folder that has NetGenius.exe. ' +
                'The Commander Keen game files (Keen 1 to 6) go in "Documents/NetGenius/games". ' +
                'NetKeen map packs only play Deathmatch: CO-OP there starts as Deathmatch. ' +
                'Every player needs the same game folder (or lets NetGenius download it from the host).'},
        };
    }

    return {
        name: 'NetGenius',
        get: [],
        executables: {
            netgenius: makeExec('Deathmatch (8 players + 4 spectators)', 12, 8, dmParams),
            netgenius_coop: makeExec('CO-OP (4 players + 4 spectators)', 8, 4, coopParams),
        },
    };
};
