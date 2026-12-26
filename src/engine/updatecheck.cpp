#include "updatecheck.h"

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

static const size_t MAX_ANSWER = 1024*1024;

static std::atomic<bool> gRunning(false);
static std::atomic<bool> gCancel(false);
static std::atomic<bool> gAsked(false);   // it answered, or failed: do not ask again

static std::mutex gNewsMutex;
static std::string gNews;                 // protected by gNewsMutex

static size_t receiveText(char *data, size_t size, size_t count, void *user)
{
    auto &text = *static_cast<std::string*>(user);
    if(text.size() + size*count > MAX_ANSWER)
        return 0;   // too much: stop
    text.append(data, size*count);
    return size*count;
}

static int checkCancel(void*, curl_off_t, curl_off_t, curl_off_t, curl_off_t)
{
    return gCancel ? 1 : 0;
}

// Only the version is needed. Inside the texts of the release every " is written as \", so this can't be fooled by them
static std::string readTag(const std::string &json)
{
    const std::string key = "\"tag_name\"";
    size_t pos = json.find(key);
    if(pos == json.npos)
        return "";
    pos = json.find_first_not_of(" \t\r\n:", pos + key.size());
    if(pos == json.npos || json[pos] != '"')
        return "";
    const size_t end = json.find('"', pos + 1);
    if(end == json.npos)
        return "";
    return json.substr(pos + 1, end - pos - 1);
}

struct UpdateCheck : public Action
{
    int handle() override
    {
        std::string answer;
        long status = 0;
        CURLcode res = CURLE_FAILED_INIT;

        CURL *curl = curl_easy_init();
        if(curl)
        {
            curl_easy_setopt(curl, CURLOPT_URL, NETGENIUS_UPDATE_URL);
            curl_easy_setopt(curl, CURLOPT_USERAGENT, "NetGenius/" NETGENIUS_VERSION);   // GitHub wants a name
            curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
            curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 5L);
            curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);
            curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);

            // Make sure that it really is GitHub who answers
            curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
            curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 2L);
#if defined(WIN32) && LIBCURL_VERSION_NUM >= 0x074700
            // with the certificates of Windows: the players do not have those of MSYS2
            curl_easy_setopt(curl, CURLOPT_SSL_OPTIONS, long(CURLSSLOPT_NATIVE_CA));
#endif

            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, receiveText);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, &answer);
            curl_easy_setopt(curl, CURLOPT_XFERINFOFUNCTION, checkCancel);
            curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);

            res = curl_easy_perform(curl);
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status);
            curl_easy_cleanup(curl);
        }

        if(res == CURLE_ABORTED_BY_CALLBACK)
        {
            gRunning = false;   // a game was started: ask again when the player comes back
            return 0;
        }

        // Without internet, or without any release, nothing happens: only the log says it
        if(res != CURLE_OK)
        {
            gLogging.ftextOut("Update check: %s<br>", curl_easy_strerror(res));
        }
        else if(status != 200)
        {
            gLogging.ftextOut("Update check: no release found (answer %d)<br>", int(status));
        }
        else
        {
            std::string tag = readTag(answer);
            if(Update_IsNewer(tag, NETGENIUS_VERSION))
            {
                if(tag[0] == 'v' || tag[0] == 'V')
                    tag.erase(0, 1);
                gLogging.ftextOut("Update check: version %s is available<br>", tag.c_str());
                std::lock_guard<std::mutex> lock(gNewsMutex);
                gNews = tag;
            }
            else
            {
                gLogging.ftextOut("Update check: this is the newest version<br>");
            }
        }

        gAsked = true;
        gRunning = false;
        return 0;
    }
};

void Update_Prepare()
{
    static const CURLcode ready = curl_global_init(CURL_GLOBAL_DEFAULT);
    (void)ready;
}

void Update_Start()
{
    if(gAsked || gRunning || !Update_IsEnabled())
        return;

    gCancel = false;
    gRunning = true;
    gThreadPool->start(new UpdateCheck, "Update check", true);
}

void Update_Cancel()
{
    gCancel = true;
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

#else

void Update_Prepare() {}
void Update_Start() {}
void Update_Cancel() {}
bool Update_TakeNews(std::string &) { return false; }

#endif // DOWNLOADER
