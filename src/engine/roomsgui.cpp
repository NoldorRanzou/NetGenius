#include "roomsgui.h"
#include "../NetRooms.h"

#include <base/CInput.h>
#include <base/GsEventContainer.h>
#include <base/GsLogging.h>
#include <fstream>

// These live in NetTest.cpp
bool NetTest_HostRoom(int connection, bool isPublic, const std::string& name);
bool NetTest_JoinRoom(const std::string& code, int connection);
bool NetTest_IsRoomOpen();
bool NetTest_IsHosting();
std::string NetTest_GetRoomCode();
std::string NetTest_GetRoomNews();
int  NetTest_GetRoomConnection();
bool NetTest_IsRoomPublic();
void NetTest_SetRoomPublic(bool isPublic);
bool NetTest_IsRoomListed();
int  NetTest_GetNetVersion();
int  NetTest_GetPort();
void NetTest_StopServer();
std::string GetMyPlayerName();   // lives in MainMenu.cpp
extern bool gTypingText;         // lives in GsApp.cpp

static const char *ROOMS_FILE = "rooms.txt";   // next to playername.txt

void RoomsGui::loadSettings()
{
    std::ifstream file(ROOMS_FILE);
    std::string name, value;
    while(file >> name && std::getline(file >> std::ws, value))
    {
        while(!value.empty() && value.back() == '\r')
            value.pop_back();
        int connection = 0;
        if(name == "name")
            mName = value.substr(0, 20);
        else if(NetRooms_ReadConnection(value, connection) && connection != NET_CONN_IP)
        {
            if(name == "join" && connection != NET_CONN_UPNP)
                mJoinConnection = connection;
            else if(name == "host")
                mHostConnection = connection;
        }
    }
    if(mName.empty())
        mName = GetMyPlayerName();
}

void RoomsGui::saveSettings()
{
    std::ofstream file(ROOMS_FILE);
    file << "join " << NetRooms_ConnectionName(mJoinConnection) << "\n"
         << "host " << NetRooms_ConnectionName(mHostConnection) << "\n"
         << "name " << mName << "\n";
}

void RoomsGui::open()
{
    loadSettings();
    mPublic = false;
    mError.clear();
    mClose = false;
    mPage = NetTest_IsHosting() ? Page::HOSTING : Page::LIST;
    build();
}

void RoomsGui::close()
{
    mpTypingText = nullptr;
    gTypingText = false;
    mpTypingBox = nullptr;
    mpList = nullptr;
    mpStatus = nullptr;
    mpNews = nullptr;
    mpDialog = nullptr;
    mClose = false;
    mRebuild = false;
    NetRooms_CloseList();
}

void RoomsGui::go(const Page page)
{
    mPage = page;
    mRebuild = true;
}

bool RoomsGui::takeJoining()
{
    const bool joining = mJoining;
    mJoining = false;
    return joining;
}

std::shared_ptr<GsButton> RoomsGui::addButton(const std::string &text, const GsRect<float> &rect,
                                              const std::function<void()> &f)
{
    return mpDialog->add(new GsButton(text, rect, f));
}

std::shared_ptr<GsText> RoomsGui::addText(const std::string &text, const float x, const float y, const float w)
{
    return mpDialog->add(new GsText(text, GsRect<float>(x, y, w, 0.05f)));
}

void RoomsGui::build()
{
    mRebuild = false;
    mpTypingText = nullptr;
    mpTypingBox = nullptr;
    gTypingText = false;
    mpList = nullptr;
    mpStatus = nullptr;
    mpNews = nullptr;
    mpDialog.reset(new CGUIDialog(GsRect<float>(0.1f, 0.1f, 0.8f, 0.85f)));
    mpDialog->initEmptyBackground();

    if(mPage == Page::LIST)
        buildList();
    else
    {
        NetRooms_CloseList();
        if(mPage == Page::CREATE)
            buildCreate();
        else
            buildHosting();
    }
}

static std::string rowText(const NetRoomRow &row)
{
    const NetRoomInfo &i = row.info;
    std::string text = i.name + "  |  ";
    text += i.episode == 0 ? "choosing a game" : i.episode == 7 ? "Keen Dreams" : "Keen " + std::to_string(i.episode);
    if(i.episode != 0)
        text += i.deathmatch ? (i.teams ? " Team DM" : " DM") : " CO-OP";
    if(i.playing && i.level > 0)
        text += " level " + std::to_string(i.level);
    text += "  |  " + std::to_string(i.players) + "/" + std::to_string(i.maxPlayers);
    if(i.spectators > 0)
        text += " +" + std::to_string(i.spectators);
    text += "  |  ~" + std::to_string(row.ping) + " ms";
    if(row.netVersion != NetTest_GetNetVersion())
        text += "  |  OTHER VERSION (" + i.version + ")";
    else if(row.loading)
        text += "  |  loading";
    return text;
}

// All the rows together, to know if something changed
static std::string listText()
{
    std::string text;
    for(const auto &row : NetRooms_GetList())
        text += row.code + rowText(row) + "\n";
    return text;
}

void RoomsGui::buildList()
{
    NetRooms_StartList();
    addText("Online rooms", 0.14f, 0.01f, 0.72f);

    mpList = mpDialog->add(new GsTextSelectionList(GsRect<float>(0.01f, 0.07f, 0.98f, 0.43f)));
    mpList->setBackgroundColor(GsColor(0xFF, 0xFF, 0xFF));
    const auto &rows = NetRooms_GetList();
    mListSerial = NetRooms_ListSerial();
    mShown = listText();
    for(const auto &row : rows)
        mpList->addText(rowText(row));
    if(!rows.empty())
        mpList->fitWithHeight(0.0f, 1.0f, 0.15f);
    for(size_t i = 0 ; i < rows.size() ; i++)
        if(rows[i].code == mSelectedCode)
            mpList->setSelection(int(i));
    mpList->setConfirmButtonEvent([this]() { join(mSelectedCode); });

    mpStatus = addText(mError.empty() ? NetRooms_ListText() : mError, 0.01f, 0.51f, 0.98f);

    auto pEnter = addButton("Enter this room", GsRect<float>(0.05f, 0.58f, 0.43f, 0.07f),
                            [this]() { join(mSelectedCode); });
    pEnter->enable(!mSelectedCode.empty());
    addButton("Refresh", GsRect<float>(0.52f, 0.58f, 0.43f, 0.07f),
              [this]() { mError.clear(); NetRooms_OpenList(); });

    auto pBox = addButton(mCode.empty() ? "Write a code..." : mCode, GsRect<float>(0.05f, 0.67f, 0.43f, 0.07f), [](){});
    std::weak_ptr<GsButton> weakBox = pBox;
    pBox->setActivationEvent([this, weakBox]() { startTyping(&mCode, weakBox.lock(), 9, true); });
    addButton("Enter with the code", GsRect<float>(0.52f, 0.67f, 0.43f, 0.07f), [this]() { join(mCode); });

    addButton(std::string("Connection: ") + NetRooms_ConnectionName(mJoinConnection),
              GsRect<float>(0.05f, 0.76f, 0.43f, 0.07f), [this]()
    {
        mJoinConnection = mJoinConnection == NET_CONN_AUTO ? NET_CONN_DIRECT
                        : mJoinConnection == NET_CONN_DIRECT ? NET_CONN_RELAY : NET_CONN_AUTO;
        saveSettings();
        mRebuild = true;
    });
    addButton("Create a room >", GsRect<float>(0.52f, 0.76f, 0.43f, 0.07f), [this]() { mError.clear(); go(Page::CREATE); });

    addButton("< Back", GsRect<float>(0.35f, 0.88f, 0.3f, 0.07f), [this]() { mClose = true; });
}

void RoomsGui::buildCreate()
{
    addText("Create a room", 0.14f, 0.01f, 0.72f);

    addText("Name of the room:", 0.05f, 0.10f, 0.9f);
    auto pBox = addButton(mName, GsRect<float>(0.2f, 0.16f, 0.6f, 0.07f), [](){});
    std::weak_ptr<GsButton> weakBox = pBox;
    pBox->setActivationEvent([this, weakBox]() { startTyping(&mName, weakBox.lock(), 20, false); });

    addButton(mPublic ? "Room: PUBLIC" : "Room: PRIVATE", GsRect<float>(0.2f, 0.27f, 0.6f, 0.07f),
              [this]() { mPublic = !mPublic; mRebuild = true; });
    addText(mPublic ? "Everybody sees it in the list." : "Only those who have your code can enter.", 0.02f, 0.35f, 0.96f);

    addButton(std::string("Connection: ") + NetRooms_ConnectionName(mHostConnection),
              GsRect<float>(0.2f, 0.43f, 0.6f, 0.07f), [this]()
    {
        mHostConnection = mHostConnection >= NET_CONN_RELAY ? int(NET_CONN_AUTO) : mHostConnection + 1;
        mRebuild = true;
    });
    std::string line1, line2;
    switch(mHostConnection)
    {
    case NET_CONN_AUTO:
        line1 = "Tries a direct connection, and if it does not work";
        line2 = "it uses the relay. The best for almost everybody.";
        break;
    case NET_CONN_DIRECT:
        line1 = "Lowest ping. You open UDP port " + std::to_string(NetTest_GetPort());
        line2 = "in your router by hand.";
        break;
    case NET_CONN_UPNP:
        line1 = "Lowest ping. Your router opens the port by itself,";
        line2 = "if it has UPnP turned on.";
        break;
    default:
        line1 = "No open ports needed, and nobody sees your IP.";
        line2 = "The ping is higher.";
        break;
    }
    addText(line1, 0.02f, 0.51f, 0.96f);
    addText(line2, 0.02f, 0.56f, 0.96f);
    if(mPublic && mHostConnection != NET_CONN_RELAY)
    {
        addText("Note: in a public room, those who see the list", 0.02f, 0.64f, 0.96f);
        addText("can learn your IP. With RELAY they can't.", 0.02f, 0.69f, 0.96f);
    }
    mpStatus = addText(mError, 0.02f, 0.77f, 0.96f);

    addButton("< Back", GsRect<float>(0.05f, 0.88f, 0.3f, 0.07f), [this]() { mError.clear(); go(Page::LIST); });
    addButton("Create", GsRect<float>(0.65f, 0.88f, 0.3f, 0.07f), [this]()
    {
        saveSettings();
        if(NetTest_HostRoom(mHostConnection, mPublic, mName))
        {
            mError.clear();
            go(Page::HOSTING);
        }
        else
        {
            mError = "UDP port " + std::to_string(NetTest_GetPort()) + " is in use. Is there another NetGenius open?";
            mRebuild = true;
        }
    });
}

// Everything that can change while this page is open
static std::string hostingState()
{
    return NetTest_GetRoomCode() + "|" + (NetTest_IsRoomPublic() ? "1" : "0") + (NetTest_IsRoomListed() ? "1" : "0")
           + "|" + NetTest_GetRoomNews();
}

void RoomsGui::buildHosting()
{
    mShown = hostingState();
    addText("Your room", 0.14f, 0.01f, 0.72f);

    if(!NetTest_IsRoomOpen())
    {
        addText("This server has no room: the others enter with your IP.", 0.02f, 0.2f, 0.96f);
    }
    else
    {
        const std::string code = NetTest_GetRoomCode();
        addText("Code of the room:", 0.05f, 0.12f, 0.9f);
        mpDialog->add(new GsText(code.empty() ? "asking for it..." : code, GsRect<float>(0.1f, 0.18f, 0.8f, 0.10f)));
        auto pCopy = addButton("Copy the code", GsRect<float>(0.25f, 0.30f, 0.5f, 0.07f), [code]()
        {
            SDL_SetClipboardText(code.c_str());
        });
        pCopy->enable(!code.empty());

        const bool isPublic = NetTest_IsRoomPublic();
        addButton(isPublic ? "Room: PUBLIC" : "Room: PRIVATE", GsRect<float>(0.25f, 0.41f, 0.5f, 0.07f),
                  [isPublic]() { NetTest_SetRoomPublic(!isPublic); });
        addText(!isPublic ? "Only those who have your code can enter."
                          : NetTest_IsRoomListed() ? "It is in the public list."
                                                   : "The public list does not have it yet. The code works.",
                0.02f, 0.49f, 0.96f);
        addText(std::string("Connection: ") + NetRooms_ConnectionName(NetTest_GetRoomConnection()), 0.02f, 0.56f, 0.96f);

        // What the router said, in two lines if it is long
        std::string news = NetTest_GetRoomNews();
        const size_t cut = news.size() > 50 ? news.rfind(' ', 50) : std::string::npos;
        mpNews = addText(news.substr(0, cut), 0.02f, 0.62f, 0.96f);
        if(cut != std::string::npos)
            addText(news.substr(cut + 1), 0.02f, 0.67f, 0.96f);
    }
    addText("Now choose a game and press Start.", 0.02f, 0.77f, 0.96f);

    addButton("Close the room", GsRect<float>(0.05f, 0.88f, 0.35f, 0.07f), [this]()
    {
        NetTest_StopServer();
        go(Page::LIST);
    });
    addButton("Choose a game >", GsRect<float>(0.55f, 0.88f, 0.4f, 0.07f), [this]() { mClose = true; });
}

void RoomsGui::join(const std::string &text)
{
    std::string code;
    if(text.empty())
        return;
    if(!NetRooms_ReadCode(text, code))
    {
        mError = "That is not a code. They have 8 letters, like K7MN-4QRT.";
        mRebuild = true;
        return;
    }
    mError.clear();
    if(NetTest_JoinRoom(code, mJoinConnection))
    {
        mJoining = true;
        mClose = true;
    }
}

// ---- Writing ----
void RoomsGui::startTyping(std::string *pText, const std::shared_ptr<GsButton> &box, const size_t most, const bool isCode)
{
    if(!box || mpTypingText)
        return;
    mpTypingText = pText;
    mpTypingBox = box;
    mTypingMost = most;
    mTypingCode = isCode;
    mLastHeld.clear();
    mLastHeld[KENTER] = true;     // the same Enter that opened the box
    pText->clear();

    // A code that was copied from a chat is already written
    if(isCode)
    {
        char *pClip = SDL_GetClipboardText();
        std::string clip = pClip ? pClip : "";
        if(pClip)
            SDL_free(pClip);
        while(!clip.empty() && isspace((unsigned char)clip.back()))
            clip.pop_back();
        NetRooms_ReadCode(clip, *pText);
    }
    gTypingText = true;
}

void RoomsGui::stopTyping(const bool enter)
{
    const bool wasCode = mTypingCode;
    if(mName.empty())
        mName = GetMyPlayerName();
    mpTypingText = nullptr;
    gTypingText = false;
    mRebuild = true;
    gInput.flushAll();
    if(enter && wasCode)
        join(mCode);
}

bool RoomsGui::keyHit(const int key)
{
    const bool held = gInput.getHoldedKey(key);
    const bool hit = held && !mLastHeld[key];
    mLastHeld[key] = held;
    return hit;
}

void RoomsGui::ponderTyping()
{
    std::string &text = *mpTypingText;
    const auto put = [&](const char c) { if(text.size() < mTypingMost) text.push_back(c); };
    for(int k = KA ; k <= KZ ; k++)
        if(keyHit(k))
            put(char('A' + (k - KA)));
    for(int k = KNUM0 ; k <= KNUM9 ; k++)
        if(keyHit(k))
            put(char('0' + (k - KNUM0)));
    if(keyHit(KMINUS))
        put('-');
    if(!mTypingCode && !text.empty() && keyHit(KSPACE))
        put(' ');
    if(keyHit(KBCKSPCE) && !text.empty())
        text.pop_back();
    mpTypingBox->setText(text + "_");
    if(keyHit(KENTER))
        stopTyping(true);
    else if(keyHit(KQUIT))
        stopTyping(false);
}

void RoomsGui::ponder()
{
    if(!mpDialog)
        return;

    if(mPage == Page::LIST)
        NetRooms_UpdateList();

    if(mpTypingText)
    {
        ponderTyping();
        mpDialog->processLogic();
        return;
    }

    if(mClose || gInput.getExitEvent())
    {
        close();
        return;
    }
    if(mPage == Page::HOSTING && hostingState() != mShown)
        mRebuild = true;
    if(mPage == Page::LIST && mListSerial != NetRooms_ListSerial())
    {
        mListSerial = NetRooms_ListSerial();
        if(listText() != mShown)
            mRebuild = true;
    }
    if(mRebuild)
        build();

    if(gInput.getPressedCommand(IC_BACK))
    {
        if(mPage == Page::CREATE)
            go(Page::LIST);
        else
            mClose = true;
        return;
    }
    for(int cmd = IC_LEFT ; cmd < MAX_COMMANDS ; cmd++)
    {
        if(gInput.getPressedCommand(cmd))
        {
            const std::shared_ptr<CEvent> cmdEvent(new CommandEvent( static_cast<InpCmd>(cmd) ));
            mpDialog->sendEvent(cmdEvent);
            break;
        }
    }
    mpDialog->processLogic();

    if(mpList)
    {
        const auto &rows = NetRooms_GetList();
        const int sel = mpList->getSelection();
        if(sel >= 0 && sel < int(rows.size()) && rows[size_t(sel)].code != mSelectedCode)
        {
            mSelectedCode = rows[size_t(sel)].code;
            mError.clear();
            mRebuild = true;
        }
        if(mpStatus && mError.empty())
            mpStatus->setText(NetRooms_ListText());
    }
}

void RoomsGui::render()
{
    if(mpDialog)
        mpDialog->processRendering();
}
