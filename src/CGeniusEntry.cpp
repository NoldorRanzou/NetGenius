
#include "../version.h"
#include "engine/updateinstall.h"   // Paso UPD3
#include "engine/updatecheck.h"     // Paso UPD5
#include "engine/core/CSettings.h"
#include <base/video/CVideoDriver.h>
#include <base/interface/MathLib.h>


#ifdef ANDROID
#include <SDL_main.h>
#endif

#ifdef __SWITCH__
extern "C" {
void switch_init();
void switch_exit();
}
#endif

#include <base/interface/FindFile.h>
#include <base/interface/CrashHandler.h>
#include <base/GsApp.h>
#include <base/GsLogging.h>
#include <base/GsTTFSystem.h>

#include "engine/CGameLauncher.h"

#include <base/audio/Audio.h>
#include <cstdlib>
#if defined(__linux__) && !defined(ANDROID)
#include <unistd.h>   // Paso LNX1: chdir, _exit
#include <cstdio>

// Paso LNX1: like on Windows, the files of NetGenius (global, server.cfg, playername.txt...)
// are next to the program, also when it is started from another folder.
// It runs before everything else, because some of those files (like the player's name)
// are read before main starts.
__attribute__((constructor(101))) static void GoToProgramFolder()
{
    char path[4096];
    const ssize_t len = readlink("/proc/self/exe", path, sizeof(path) - 1);
    if(len <= 0)
        return;
    path[len] = 0;
    char *slash = path;
    for(char *c = path; *c; c++)
        if(*c == '/')
            slash = c;
    *slash = 0;
    if(chdir(path[0] ? path : "/") != 0)
        std::fprintf(stderr, "Could not go to the folder of NetGenius\n");
}
#endif

/**
 * @brief registerEvents Register all events, which are
 *        identified through strings mostly using XML data
 */
void registerEvents()
{
    REGISTER_EV_FACTORY(GMQuit);
}

// Network functions (defined in NetTest.cpp)
bool NetTest_Init();
void NetTest_Shutdown();
bool NetTest_StartServer();
void NetTest_StopServer();
bool NetTest_Connect(const char* ip);   // an IP, or the code of a room: "K7MN-4QRT"
void NetTest_SetRoomArg(const char* name, const char* value);   // Paso SALA2
void NetTest_StopClient();
void NetTest_SetPort(int port);
void NetTest_SetMaxPing(int ms);
void NetTest_SetMaxSpectators(int n);  // Paso 187
void NetTest_SetSpectate(bool on);  // Paso 172b
void NetTest_SetSpecChat(int on);   // Paso 197
void NetTest_SetDedicated(bool on); // Paso 111a
void NetTest_AddArgSetting(const char* name, const char* value);  // Paso 501c
void SetMyPlayerNameFromLaunch(const std::string& raw);  // Paso 503b: lives in MainMenu.cpp
extern int gMyTeam;  // Paso 503b: lives in NetTest.cpp (0 = RED, 1 = BLUE)

/**
 * @brief  This is the function where CG begins
 *
 * @param	argc   	number of arguments
 * @param	argv   	pointer to  char arrays where
 * 					where the passed arguments are stored
 * 					in the process
 * @return	        This always returns 0. If
 * 					some errors appear, take a look
 * 					at the Logfile.
 *
 */
#ifdef __cplusplus
extern "C" {
#endif

int CommanderGenius_Run(int argc, char *argv[]) 
{

#if SDL_VERSION_ATLEAST(2, 0, 0)
#ifdef ANDROID
    SDL_SetMainReady( );
#endif
#endif

#if __SWITCH__
    switch_init();
#endif

    const std::string appName = "NetGenius";
    gApp.setName(appName);

    // Check if CG should look into a given directory
    std::string binary_dir;
    if(argc >= 1)
    {
        binary_dir = argv[0];
        size_t slashpos = findLastPathSep(binary_dir);

        if(slashpos != std::string::npos)
        {
            binary_dir.erase(slashpos);
            binary_dir = SystemNativeToUtf8(binary_dir);
        }
        else
        {
            binary_dir = ".";
        }
    }
    else
    {
        warnings << "Binary-argument not given, assuming current dir" << endl;
        binary_dir = ".";
    }

#if defined(__linux__) && !defined(ANDROID)
    // Paso LNX1: GoToProgramFolder already went to the folder of the program
    binary_dir = ".";

    // A rented server has no screen: draw nowhere
    for(int i = 1; i < argc; i++)
        if(std::string(argv[i]) == "-dedicated" && !getenv("DISPLAY") && !getenv("WAYLAND_DISPLAY"))
            setenv("SDL_VIDEODRIVER", "dummy", 0);
#endif

    SetBinaryDir( GetAbsolutePath(binary_dir) );

    notes << "Initializing ThreadPool..." << endl;

    CrashHandler::init();

    InitThreadPool();

    registerEvents();

    const auto cfgFName = gSettings.getConfigFileName();
    notes << "Configuration filename is: " << cfgFName << endl;
    InitSearchPaths(cfgFName);
    printSearchPaths();


    bool enableLogfile;
    gSettings.loadGenerals(enableLogfile);

    if( !gLogging.initLogSystem("NGLog.html", appName, NETGENIUS_VERSION " (Commander Genius " CGVERSION ")", enableLogfile) )
    {
        errors << "Not even able to create \"NGLog.html\"." << endl;
        return 1;
    }

    gLogging.textOut(FONTCOLORS::GREEN,"Created Log file...\n");

    gLogging.textOut(FONTCOLORS::GREEN,"Initializing TTF driver...\n");

    if(!gTTFDriver.init())
    {
        errors << "Failed loading the TTF Driver." << endl;
        gLogging.textOut(FONTCOLORS::RED,"Failed loading the TTF Driver.\n");
        return 1;
    }

    gLogging.textOut(FONTCOLORS::GREEN,"Initializing Video driver...\n");    

    // Init Video Driver with SDL all together
    if( !gVideoDriver.init() )
    {
        errors << "Failed loading the Video Driver." << endl;
        gLogging.textOut(FONTCOLORS::RED,"Failed loading the Video Driver.\n");
        return 1;
    }

    gLogging.textOut(FONTCOLORS::GREEN, "Loading driver settings...\n");

    // Check if there are settings on the PC/Device, otherwise use defaults.
    if( !gSettings.loadDrvCfg() )
    {
        gLogging.textOut(FONTCOLORS::BLUE,"First time message: NG didn't find the driver config file. ");
        gLogging.textOut(FONTCOLORS::BLUE,"However, it generated some default values and will save them now.\n");
        gSettings.saveDrvCfg();
        gSettings.saveGameSpecSettings("Launcher");
    }

    gLogging.textOut(FONTCOLORS::GREEN,"Loading game options...\n");
    if(!gSettings.loadGameOptions())
    {
        gLogging.textOut(FONTCOLORS::RED,"Cannot load defaults...\n");
        gSettings.loadDefaultGameCfg();
    }

    // Paso 112a: a dedicated server plays no sound (nobody is listening)
    bool dedicatedMode = false;
    for(int i = 1; i < argc; i++)
        if(std::string(argv[i]) == "-dedicated")
            dedicatedMode = true;

    if(dedicatedMode)
    {
        gLogging.textOut(FONTCOLORS::GREEN,"[NET] Dedicated server: sound is off\n");
        // Paso 122b: draw with the processor, so no graphics card is needed (VPS)
        SDL_SetHintWithPriority(SDL_HINT_RENDER_DRIVER, "software", SDL_HINT_OVERRIDE);
        gLogging.textOut(FONTCOLORS::GREEN,"[NET] Dedicated server: software drawing\n");
    }
    else
    {
        gLogging.textOut(FONTCOLORS::GREEN,"Initializing the Sound system...\n");
        if(!gAudio.init())
        {
            gLogging.textOut(FONTCOLORS::RED,"Failed to init the sound system...\n");
        }
    }

    gLogging.textOut(FONTCOLORS::GREEN,"Initializing Network (ENet)...\n");
    if(!NetTest_Init())
    {
        gLogging.textOut(FONTCOLORS::RED,"Failed to init ENet...\n");
    }
    
    // If the game was started with "-port 7778", use that port
    // (this goes BEFORE starting the server or connecting)
    for(int i = 1; i + 1 < argc; i++)
    {
        if(std::string(argv[i]) == "-port")
        {
            NetTest_SetPort(std::atoi(argv[i + 1]));
        }
    // "-maxping 250": kick players whose ping stays above 250 ms
        if(std::string(argv[i]) == "-maxping")
        {
            NetTest_SetMaxPing(std::atoi(argv[i + 1]));
        }
     // Paso 187: "-maxspec 2": how many spectators may watch (0 to 4)
        if(std::string(argv[i]) == "-maxspec")
        {
            NetTest_SetMaxSpectators(std::atoi(argv[i + 1]));
        }
    // Paso 197: "-specchat 0" = players do not read spectators
        if(std::string(argv[i]) == "-specchat")
        {
            NetTest_SetSpecChat(std::atoi(argv[i + 1]));
        }
                // Paso 501c: server.cfg settings as launch arguments ("-fraglimit 20 -items fast")
        {
            static const char* cfgNames[] = {"mode", "players", "game", "levels",
                "fraglimit", "timelimit", "monsters", "suicide", "teams",
                "items", "ammo", "shield", "lives", "cooplives",
                "cheats", "votes", "run", "autoupdate"};  // Paso 510a
            for (const char* n : cfgNames)
                if (std::string(argv[i]) == std::string("-") + n)
                    NetTest_AddArgSetting(n, argv[i + 1]);
        }
        // Paso SALA2: "-connection relay", "-public 1", "-roomname X": how others enter, or how we enter
        for (const char* n : {"connection", "public", "roomname", "roomserver"})
            if (std::string(argv[i]) == std::string("-") + n)
                NetTest_SetRoomArg(n, argv[i + 1]);
                // Paso 503b: "-name PLAYER" = my name for this time, "-team blue" = my team
        if(std::string(argv[i]) == "-name")
            SetMyPlayerNameFromLaunch(argv[i + 1]);
        if(std::string(argv[i]) == "-team")
        {
            const std::string team = argv[i + 1];
            gMyTeam = (team == "blue" || team == "BLUE" || team == "1") ? 1 : 0;  // Anything else = RED
        }
    }
    
    // Paso 172b: "-spectate" = join to watch, without a Keen
    // (read BEFORE "-connect", so the server gets the note on the first call)
    for(int i = 1; i < argc; i++)
    {
        if(std::string(argv[i]) == "-spectate")
        {
            NetTest_SetSpectate(true);
        }
    }

      // If the game was started with "-server", start the server
    for(int i = 1; i < argc; i++)
    {
        if(std::string(argv[i]) == "-server")
        {
            NetTest_StartServer();
        }
        // Paso 110: "-dedicated" = server with no player of its own
        // (for now it starts the server like "-server" and says so)
        if(std::string(argv[i]) == "-dedicated")
        {
            gLogging.textOut(FONTCOLORS::GREEN,"[NET] Dedicated server mode ON\n");
            NetTest_SetDedicated(true);
            NetTest_StartServer();
        }
        // "-connect" connects to a server. Default IP = this same PC.
        if(std::string(argv[i]) == "-connect")
        {
            const char* ip = (i + 1 < argc) ? argv[i + 1] : "127.0.0.1";
            NetTest_Connect(ip);
        }
    }

    ////////////////////////////////////////////////////
    // Initialize CG and run the main cycle if worthy //
    ////////////////////////////////////////////////////
    gLogging.textOut(FONTCOLORS::GREEN,"Starting App cycle...\n");

    if( !gApp.init( argc, argv ) )
    {
        gLogging.textOut(FONTCOLORS::RED,"Failed to init the app cycle ...\n");
        gLogging.closeIt();
        return 1;
    }

    setupLookupTables();

    ////////////////////////////////
    // Set GameLauncher as Engine //
    ////////////////////////////////
    gApp.setEngine(new GameLauncher());

    //////////////////////////////
    // Run the Commander Genius //
    //////////////////////////////
    gApp.runMainCycle();

    ////////////////////////////////
    // Tear down Commander Genius //
    ////////////////////////////////
    gApp.deinit();
    NetTest_StopClient();
    NetTest_StopServer();
    NetTest_Shutdown();

    gLogging.textOut(FONTCOLORS::GREEN,"Saving Display settings...\n");
    gSettings.saveDispCfg();

    gLogging.textOut(FONTCOLORS::GREEN,"Tearing down thread pool...\n");
    Update_Cancel();   // Paso UPD5: do not wait for a download that a server has not finished
    UnInitThreadPool();

    gLogging.closeIt();

#if __SWITCH__
    switch_exit();
#endif
    CrashHandler::uninit();

    const int exitCode = Update_FinishOnExit();   // Paso UPD3: nothing else is running now

#if defined(__linux__) && !defined(ANDROID)
    // Paso LNX1: everything is saved. Leave at once, because the helper threads are still
    // alive: the console one makes a normal exit wait for one more Enter, and the network
    // one crashes when SDL is unloaded under it.
    std::fflush(stdout);
    std::fflush(stderr);
    _exit(exitCode);
#endif
    return exitCode;
}


#ifdef __cplusplus
}
#endif
