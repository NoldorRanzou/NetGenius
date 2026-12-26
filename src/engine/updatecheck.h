#ifndef UPDATECHECK_H
#define UPDATECHECK_H

#include <string>

// Paso UPD2: asks GitHub, in the background, if there is a newer NetGenius

/**
 * @brief Update_IsEnabled  The "Check for updates" option of the game list (kept in checkupdates.txt, on by default)
 */
bool Update_IsEnabled();
void Update_SetEnabled(const bool enabled);

/**
 * @brief Update_Prepare  Call it before any download starts: the first use of the network library must not
 *                        happen in two threads at the same time
 */
void Update_Prepare();

/**
 * @brief Update_Start  Asks once each time that NetGenius is opened. It returns at once.
 */
void Update_Start();

/**
 * @brief Update_Cancel  A game starts or NetGenius closes: do not make anybody wait for the answer
 */
void Update_Cancel();

/**
 * @brief Update_TakeNews  True only once, when there is a newer version
 * @param version          Its number, for example "1.1"
 */
bool Update_TakeNews(std::string &version);

/**
 * @brief Update_IsNewer  Compares by numbers: "1.10" is newer than "1.9"
 */
bool Update_IsNewer(const std::string &candidate, const std::string &current);

/**
 * @brief Update_PageUrl  The page where the player downloads the newest version
 */
std::string Update_PageUrl();

#endif // UPDATECHECK_H
