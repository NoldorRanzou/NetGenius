#include "updatecheck.h"
#include "updateinstall.h"

#include "../version.h"

#include <base/GsLogging.h>
#include <base/interface/ThreadPool.h>

#include <algorithm>
#include <fstream>
#include <vector>

#ifdef DOWNLOADER

#ifdef WIN32
#include <winsock2.h>
#include <windows.h>
#endif

#include <curl/curl.h>

#include <atomic>
#include <mutex>

#endif // DOWNLOADER

static const char *OPTION_FILE = "checkupdates.txt";

static bool loadOption()
{
    std::ifstream file(OPTION_FILE);
    int value = 1;
    if(!(file >> value))
        value = 1;   // no file yet: on
    return value != 0;
}

static bool &optionValue()
{
    static bool enabled = loadOption();
    return enabled;
}

bool Update_IsEnabled()
{
    return optionValue();
}

void Update_SetEnabled(const bool enabled)
{
    optionValue() = enabled;
    std::ofstream file(OPTION_FILE);
    file << (enabled ? 1 : 0) << "\n";
}

std::string Update_PageUrl()
{
    return "https://github.com/NoldorRanzou/NetGenius/releases/latest";
}

// "v1.2.3" -> 1, 2, 3. Empty if it is not a version number
static std::vector<int> versionNumbers(const std::string &text)
{
    std::vector<int> numbers;
    size_t i = (!text.empty() && (text[0] == 'v' || text[0] == 'V')) ? 1 : 0;

    while(true)
    {
        int value = 0;
        size_t digits = 0;
        for(; i < text.size() && text[i] >= '0' && text[i] <= '9'; i++, digits++)
            value = value*10 + (text[i] - '0');

        if(digits == 0 || digits > 6)
            return {};
        numbers.push_back(value);

        if(i == text.size())
            return numbers;
        if(text[i++] != '.')
            return {};
    }
}

bool Update_IsNewer(const std::string &candidate, const std::string &current)
{
    auto a = versionNumbers(candidate);
    auto b = versionNumbers(current);
    if(a.empty() || b.empty())
        return false;

    const size_t size = (std::max)(a.size(), b.size());   // ( ): windows.h has a macro called max
    a.resize(size, 0);   // 1.1 = 1.1.0
    b.resize(size, 0);
    return a > b;
}

#ifdef DOWNLOADER

// GitHub answers with the newest release that is not a draft or a pre-release
#ifndef NETGENIUS_UPDATE_URL
#define NETGENIUS_UPDATE_URL "https://api.github.com/repos/NoldorRanzou/NetGenius/releases/latest"
#endif

// The files of the releases must come from here
#ifndef NETGENIUS_FILES_URL
#define NETGENIUS_FILES_URL "https://github.com/NoldorRanzou/NetGenius/releases/download/"
#endif

static const size_t MAX_ANSWER = 1024*1024;
static const size_t MAX_ZIP = 300*1024*1024;

static std::atomic<bool> gRunning(false);
static std::atomic<bool> gCancel(false);
static std::atomic<bool> gAsked(false);   // it answered, or failed: do not ask again

static std::atomic<bool> gReady(false);   // the new files are unpacked
static std::atomic<int> gPercent(-1);     // of the download, -1 = there is no download

static bool gToJoin = false;              // Paso UPD4: a server is waiting for us

static std::mutex gNewsMutex;
static std::string gNews;                 // protected by gNewsMutex: a version that the player must get himself
static std::string gComing;               // protected by gNewsMutex: the version that we are downloading

struct Download
{
    std::string data;
    size_t limit = 0;
};

static size_t receiveData(char *data, size_t size, size_t count, void *user)
{
    auto &download = *static_cast<Download*>(user);
    if(download.data.size() + size*count > download.limit)
        return 0;   // too much: stop
    download.data.append(data, size*count);
    return size*count;
}

static int onProgress(void*, curl_off_t total, curl_off_t now, curl_off_t, curl_off_t)
{
    if(gPercent >= 0 && total > 0)
        gPercent = int(now * 100 / total);
    return gCancel ? 1 : 0;
}

// Gets one address. Returns the HTTP answer (200 = fine), or 0 if there was no answer
static long getUrl(const std::string &url, Download &download, CURLcode &res)
{
    long status = 0;
    res = CURLE_FAILED_INIT;

    CURL *curl = curl_easy_init();
    if(!curl)
        return 0;

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "NetGenius/" NETGENIUS_VERSION);   // GitHub wants a name
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 5L);
    curl_easy_setopt(curl, CURLOPT_LOW_SPEED_LIMIT, 500L);   // nothing arrives for 10 seconds: give up
    curl_easy_setopt(curl, CURLOPT_LOW_SPEED_TIME, 10L);
    curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);

    // Make sure that it really is GitHub who answers
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 2L);
#if defined(WIN32) && LIBCURL_VERSION_NUM >= 0x074700
    // with the certificates of Windows: the players do not have those of MSYS2
    curl_easy_setopt(curl, CURLOPT_SSL_OPTIONS, long(CURLSSLOPT_NATIVE_CA));
#elif defined(__linux__) && !defined(ANDROID)
    // Paso LNX1: our curl comes with NetGenius, and each Linux has its certificates in another place
    for(const char *path : { "/etc/ssl/certs/ca-certificates.crt",                  // Debian, Ubuntu, Arch
                             "/etc/pki/ca-trust/extracted/pem/tls-ca-bundle.pem",   // Fedora
                             "/etc/pki/tls/certs/ca-bundle.crt",                    // older Fedora, RHEL
                             "/etc/ssl/ca-bundle.pem" })                            // openSUSE
    {
        if(std::ifstream(path).good())
        {
            curl_easy_setopt(curl, CURLOPT_CAINFO, path);
            break;
        }
    }
#endif

    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, receiveData);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &download);
    curl_easy_setopt(curl, CURLOPT_XFERINFOFUNCTION, onProgress);
    curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);

    res = curl_easy_perform(curl);
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status);
    curl_easy_cleanup(curl);
    return (res == CURLE_OK) ? status : 0;
}

// Reads "key": "value", looking from pos on, and moves pos behind it. "" if it is not there.
// Inside the texts of the release every " is written as \", so this can't be fooled by them
static std::string readText(const std::string &json, const std::string &name, size_t &pos)
{
    const std::string key = "\"" + name + "\"";
    pos = json.find(key, pos);
    if(pos == json.npos)
        return "";
    pos = json.find_first_not_of(" \t\r\n:", pos + key.size());
    if(pos == json.npos || json[pos] != '"')
        return "";
    const size_t start = pos + 1;
    const size_t end = json.find('"', start);
    if(end == json.npos)
        return "";
    pos = end + 1;
    return json.substr(start, end - start);
}

// The address of NetGenius-1.1.zip (NetGenius-1.1-linux.tar.gz) in the release, and its SHA-256
static bool findZip(const std::string &json, const std::string &version, std::string &url, std::string &sha256)
{
#ifdef _WIN32
    const std::string wanted = "NetGenius-" + version + ".zip";
#else
    const std::string wanted = "NetGenius-" + version + "-linux.tar.gz";
#endif

    size_t pos = json.find("\"assets\"");
    while(pos != json.npos)
    {
        if(readText(json, "name", pos) != wanted)
            continue;

        // The next file has a "name" too: do not read its values
        const size_t next = json.find("\"name\"", pos);
        const std::string file = json.substr(pos, next == json.npos ? next : next - pos);
        size_t p = 0;
        sha256 = readText(file, "digest", p);
        p = 0;
        url = readText(file, "browser_download_url", p);

        const std::string kind = "sha256:";
        if(sha256.compare(0, kind.size(), kind) != 0 || url.rfind(NETGENIUS_FILES_URL, 0) != 0)
            return false;
        sha256.erase(0, kind.size());
        return true;
    }
    return false;
}

struct UpdateCheck : public Action
{
    int handle() override
    {
        gAsked = lookForUpdate();
        gPercent = -1;
        gRunning = false;
        return 0;
    }

    // False: a game was started. Ask again when the player comes back
    bool lookForUpdate()
    {
        Download answer;
        answer.limit = MAX_ANSWER;
        CURLcode res;
        const long status = getUrl(NETGENIUS_UPDATE_URL, answer, res);

        if(res == CURLE_ABORTED_BY_CALLBACK)
            return false;

        // Without internet, or without any release, nothing happens: only the log says it
        if(res != CURLE_OK)
        {
            gLogging.ftextOut("Update: %s<br>", curl_easy_strerror(res));
            return true;
        }
        if(status != 200)
        {
            gLogging.ftextOut("Update: no release found (answer %d)<br>", int(status));
            return true;
        }

        size_t pos = 0;
        std::string version = readText(answer.data, "tag_name", pos);
        if(!Update_IsNewer(version, NETGENIUS_VERSION))
        {
            gLogging.ftextOut("Update: this is the newest version<br>");
            return true;
        }
        if(version[0] == 'v' || version[0] == 'V')
            version.erase(0, 1);
        gLogging.ftextOut("Update: version %s is available<br>", version.c_str());

        std::string error;
        if(prepareInstall(answer.data, version, error))
        {
            Update_InstallOnExit(version);
            gReady = true;
            gLogging.ftextOut("Update: version %s is ready<br>", version.c_str());
            return true;
        }
        if(gCancel)
            return false;

        gLogging.ftextOut("Update: it can't be installed automatically: %s<br>", error.c_str());
        std::lock_guard<std::mutex> lock(gNewsMutex);
        gNews = version;
        return true;
    }

    bool prepareInstall(const std::string &json, const std::string &version, std::string &error)
    {
        std::string url, sha256;
        if(!findZip(json, version, url, sha256))
        {
            error = "the release has no download for it";
            return false;
        }
        if(!Update_CanInstall(version))
        {
            error = "not possible in this folder, or it was tried before";
            return false;
        }

        {
            std::lock_guard<std::mutex> lock(gNewsMutex);
            gComing = version;
        }
        gPercent = 0;

        Download zip;
        zip.limit = MAX_ZIP;
        CURLcode res;
        const long status = getUrl(url, zip, res);
        if(status != 200)
        {
            error = (res != CURLE_OK) ? curl_easy_strerror(res) : "the download was not found";
            return false;
        }
        return Update_Unpack(zip.data, sha256, error) && !gCancel;
    }
};

static std::string gInstalled;   // the version that was installed when NetGenius was opened

void Update_Prepare()
{
    static bool done = false;
    if(done)
        return;
    done = true;
    curl_global_init(CURL_GLOBAL_DEFAULT);
    gInstalled = Update_CleanUp();
}

void Update_Start()
{
    if(gAsked || gRunning || !Update_IsEnabled())
        return;

    gCancel = false;
    gRunning = true;
    gThreadPool->start(new UpdateCheck, "Update check", true);
}

bool Update_StartServer()
{
    if(gRunning || gReady)
        return false;

    gCancel = false;
    gRunning = true;
    gThreadPool->start(new UpdateCheck, "Update check", true);
    return true;
}

std::string Update_GetVersion()
{
    std::lock_guard<std::mutex> lock(gNewsMutex);
    return gComing;
}

void Update_SetToJoin()
{
    gToJoin = true;
    gAsked = false;   // maybe the last answer is some hours old
}

bool Update_IsToJoin()
{
    return gToJoin;
}

bool Update_IsFinished()
{
    return gAsked && !gRunning;
}

void Update_Cancel()
{
    gCancel = true;
    gToJoin = false;
}

bool Update_TakeNews(std::string &version)
{
    std::lock_guard<std::mutex> lock(gNewsMutex);
    if(gNews.empty())
        return false;
    version = gNews;
    gNews.clear();
    return true;
}

bool Update_TakeInstalled(std::string &version)
{
    version = gInstalled;
    gInstalled.clear();
    return !version.empty();
}

bool Update_IsReady()
{
    return gReady;
}

std::string Update_GetStatus()
{
    const int percent = gPercent;
    if(percent < 0)
        return gToJoin ? "Looking for an update..." : "";
    if(gToJoin)
        return "Updating to join: " + std::to_string(percent) + "%";
    std::lock_guard<std::mutex> lock(gNewsMutex);
    return "Downloading " + gComing + ": " + std::to_string(percent) + "%";
}

#else

bool Update_TakeInstalled(std::string &) { return false; }
bool Update_IsReady() { return false; }
std::string Update_GetStatus() { return ""; }
void Update_Prepare() {}
void Update_Start() {}
bool Update_StartServer() { return true; }
std::string Update_GetVersion() { return ""; }
void Update_SetToJoin() {}
bool Update_IsToJoin() { return false; }
bool Update_IsFinished() { return true; }
void Update_Cancel() {}
bool Update_TakeNews(std::string &) { return false; }

#endif // DOWNLOADER
