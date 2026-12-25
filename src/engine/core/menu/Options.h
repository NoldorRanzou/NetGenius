/*
 * COptions.h
 *
 *  Created on: 28.11.2009
 *      Author: gerstrong
 */

#ifndef COPTIONS_H_
#define COPTIONS_H_

#include "engine/core/menu/GameMenu.h"
#include "widgets/Switch.h"
#include <list>
#include <set>

#include "engine/core/CBehaviorEngine.h"


class COptions : public GameMenu
{
public:
    COptions(const Style style);

    void refresh();

    void ponder(const float);

	void release();

private:
    std::list<Switch*> mpOptionList;
    std::set<GameOption> mHiddenOptions;   // Paso OPT2: options that this menu does not show
};

#endif /* COPTIONS_H_ */
