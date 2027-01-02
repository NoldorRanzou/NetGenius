#ifndef ROOMSGUI_H
#define ROOMSGUI_H

/**
 * Paso SALA7: the window "Online rooms" of the game list: the public rooms, entering with a code
 * and opening a room of our own. Like the window "+ More" (DownloadGui), it lives inside the GameLauncher.
 */
#include <widgets/GsDialog.h>
#include <widgets/GsText.h>
#include <widgets/GsButton.h>
#include <widgets/GsTextSelectionList.h>

#include <map>
#include <memory>
#include <string>

class RoomsGui
{
public:
    void open();
    void close();
    bool isOpen() const { return mpDialog != nullptr; }

    void ponder();
    void render();

    // true only once: we are calling a room, so the game list must follow its host
    bool takeJoining();

private:
    enum class Page { LIST, CREATE, HOSTING };

    void build();                 // Draws the current page again
    void buildList();
    void buildCreate();
    void buildHosting();
    void go(const Page page);

    std::shared_ptr<GsButton> addButton(const std::string &text, const GsRect<float> &rect,
                                        const std::function<void()> &f);
    std::shared_ptr<GsText> addText(const std::string &text, const float x, const float y, const float w);

    void startTyping(std::string *pText, const std::shared_ptr<GsButton> &box, const size_t most, const bool isCode);
    void stopTyping(const bool enter);
    void ponderTyping();
    bool keyHit(const int key);

    void join(const std::string &code);
    void loadSettings();
    void saveSettings();

    std::unique_ptr<CGUIDialog> mpDialog;
    Page mPage = Page::LIST;
    bool mRebuild = false;        // Never inside a button: it would delete itself
    bool mClose = false;

    std::shared_ptr<GsTextSelectionList> mpList;
    std::shared_ptr<GsText> mpStatus;
    std::shared_ptr<GsText> mpNews;
    int mListSerial = -1;
    std::string mSelectedCode;
    std::string mShown;           // What the page of our room shows now

    std::string mCode;            // What the player wrote
    std::string mError;
    std::string mName;            // Name of our room
    int mJoinConnection = 1;      // NET_CONN_AUTO
    int mHostConnection = 1;
    bool mPublic = false;         // A room always starts private

    std::string *mpTypingText = nullptr;
    std::shared_ptr<GsButton> mpTypingBox;
    size_t mTypingMost = 0;
    bool mTypingCode = false;
    std::map<int, bool> mLastHeld;

    bool mJoining = false;
};

#endif // ROOMSGUI_H
