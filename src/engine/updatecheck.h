#ifndef UPDATECHECK_H
#define UPDATECHECK_H

#include <string>

// Paso UPD2: asks GitHub, in the background, if there is a newer NetGenius.
// Paso UPD3: downloads it too, and it is installed when NetGenius closes (see updateinstall.h)

/**
 * @brief Update_IsEnabled  The "Automatic updates" option of the game list (kept in checkupdates.txt, on by default)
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
 * @brief Update_StartServer  Paso UPD5: the dedicated server asks, many times while it is open
 * @return                    False: it is still busy with the last question
 */
bool Update_StartServer();

/**
 * @brief Update_GetVersion  The version that was downloaded
 */
std::string Update_GetVersion();

/**
 * @brief Update_SetToJoin  Paso UPD4: a server rejected us because our version is old: ask again,
 *                          and after the update call the same server
 */
void Update_SetToJoin();
bool Update_IsToJoin();

/**
 * @brief Update_IsFinished  We have the answer: nothing more will come
 */
bool Update_IsFinished();

/**
 * @brief Update_Cancel  A game starts or NetGenius closes: do not make anybody wait for the answer
 */
void Update_Cancel();

/**
 * @brief Update_IsReady  The new version is downloaded: NetGenius should close and open again to install it
 */
bool Update_IsReady();

/**
 * @brief Update_GetStatus  Text of the download for the screen, "" = there is none
 */
std::string Update_GetStatus();

/**
 * @brief Update_TakeInstalled  True only once, after an update: the version that was installed
 */
bool Update_TakeInstalled(std::string &version);

/**
 * @brief Update_TakeNews  True only once, when there is a newer version that could not be installed by itself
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
