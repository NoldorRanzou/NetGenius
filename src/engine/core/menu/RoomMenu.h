#ifndef ROOMMENU_H
#define ROOMMENU_H

// Paso SALA8: "Room" in the main menu: the code of our room, while we play as host

#include "GameMenu.h"
#include "widgets/Button.h"
#include <widgets/GsText.h>
#include <SDL.h>
#include <string>

// These live in NetTest.cpp
bool NetTest_IsRoomOpen();
std::string NetTest_GetRoomCode();
bool NetTest_IsRoomPublic();
void NetTest_SetRoomPublic(bool isPublic);

class CRoomMenu : public GameMenu
{
public:
    CRoomMenu(const Style style) :
        GameMenu( GsRect<float>(0.15f, 0.3f, 0.7f, 0.35f), style )
    {
        mpCode = mpMenuDialog->add( new GameButton( codeText(),
            []() { SDL_SetClipboardText(NetTest_GetRoomCode().c_str()); }, style ) );
        mpPublic = mpMenuDialog->add( new GameButton( publicText(),
            []() { NetTest_SetRoomPublic(!NetTest_IsRoomPublic()); }, style ) );
        mpMenuDialog->add( new GameButton( "COPY THE CODE",
            []() { SDL_SetClipboardText(NetTest_GetRoomCode().c_str()); }, style ) );

        mpMenuDialog->fit();
        mpMenuDialog->setSelection(0);
    }

    void ponder(const float deltaT) override
    {
        GameMenu::ponder(deltaT);
        mpCode->setText(codeText());
        mpPublic->setText(publicText());
    }

private:
    static std::string codeText()
    {
        const std::string code = NetTest_GetRoomCode();
        return "CODE " + (code.empty() ? std::string("...") : code);
    }
    static std::string publicText()
    {
        return NetTest_IsRoomPublic() ? "ROOM: PUBLIC" : "ROOM: PRIVATE";
    }

    std::shared_ptr<GameButton> mpCode;
    std::shared_ptr<GameButton> mpPublic;
};

#endif // ROOMMENU_H
