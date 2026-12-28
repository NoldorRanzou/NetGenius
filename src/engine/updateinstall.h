#ifndef UPDATEINSTALL_H
#define UPDATEINSTALL_H

#include <string>

// Paso UPD3: puts the files of a new version in the folder of NetGenius. No network here: see updatecheck.cpp
//
// The files that are in use (NetGenius.exe and the DLLs) can't be overwritten, but Windows lets us move them:
//   update/new   the new files, until they are moved to the folder of NetGenius
//   update/old   the files of the old version. If something fails they go back; the next start deletes them

/**
 * @brief Update_CleanUp  Call it once when the game list opens: deletes what the last update left
 * @return                The version that was just installed, or "" if there is no news
 */
std::string Update_CleanUp();

/**
 * @brief Update_SetServer  Paso UPD5: this is a dedicated server. It installs only when it restarts by itself (never
 *                          with QUIT), and on Linux too: the players of Linux get a message instead
 */
void Update_SetServer();

/**
 * @brief Update_CanInstall  False: only tell the player. For example if the folder can't be written, if another
 *                           NetGenius is open, or if this same version was tried before and it did not work
 */
bool Update_CanInstall(const std::string &version);

/**
 * @brief Update_Unpack  Unpacks the zip in update/new, only if it is exactly the file that GitHub has
 * @param zip            Contents of the zip file
 * @param sha256         Its SHA-256 in hexadecimal, given by GitHub
 * @param error          What went wrong
 */
bool Update_Unpack(const std::string &zip, const std::string &sha256, std::string &error);

/**
 * @brief Update_InstallOnExit  The files are ready: Update_FinishOnExit will install them
 */
void Update_InstallOnExit(const std::string &version);

/**
 * @brief Update_OpenAgain  Open NetGenius again after installing. The caller closes it
 * @param sameArguments     Paso UPD4: true = like it was opened now (with "-connect" it joins the server again),
 *                          false = like with a double click
 */
void Update_OpenAgain(const bool sameArguments);

/**
 * @brief Update_FinishOnExit  The very last thing before NetGenius ends: moves the files if there is an update
 * @return                     The exit code: 0, or 75 = "updated": startserver.bat / startserver.sh opens the server again
 */
int Update_FinishOnExit();

std::string Update_Sha256(const std::string &data);

#endif // UPDATEINSTALL_H
