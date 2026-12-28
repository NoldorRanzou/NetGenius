#include "updateinstall.h"

#include "../version.h"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <fcntl.h>
#include <sys/file.h>
#include <unistd.h>
#endif

#include <zlib.h>

#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <string>
#include <thread>
#include <utility>
#include <vector>

namespace fs = std::filesystem;

// The zip of the releases is for Windows, the tar.gz for Linux with 64 bits.
// On Linux only the dedicated servers install it. The others only tell that there is a new version
#ifdef _WIN32
static bool gCanInstall = true;
static const char *EXE_NAME = "NetGenius.exe";
#else
static bool gCanInstall = false;
static const char *EXE_NAME = "NetGenius";
#endif

static bool gServer = false;            // Paso UPD5: we are a dedicated server
static const int EXIT_UPDATED = 75;     // startserver.bat and startserver.sh know this number

// The player changes this one: it is never replaced
static const char *KEEP_FILE = "server.cfg";

static const uint64_t MAX_UNPACKED = 1024ull*1024*1024;

static std::string gInstallVersion;   // not empty: install on exit
static bool gOpenAgain = false;
static bool gSameArguments = true;    // Paso UPD4


static fs::path findExe()
{
#ifdef _WIN32
    std::vector<wchar_t> name(32768);
    const DWORD size = GetModuleFileNameW(nullptr, name.data(), DWORD(name.size()));
    if(size == 0 || size >= name.size())
        return {};
    return fs::path(std::wstring(name.data(), size));
#else
    std::error_code ec;
    return fs::read_symlink("/proc/self/exe", ec);
#endif
}

// Asked only once: on some systems the answer changes when we move the file
static const fs::path &exePath()
{
    static const fs::path path = findExe();
    return path;
}

static fs::path updateDir()
{
    return exePath().parent_path() / "update";
}

// The version that we tried to install the last time
static fs::path lastFile()
{
    return updateDir() / "last.txt";
}

static std::string readLast()
{
    std::ifstream file(lastFile());
    std::string version;
    file >> version;
    return version;
}

// Only one NetGenius at a time may touch the update folder of its own folder. It is ours until NetGenius closes
#ifdef _WIN32
static HANDLE gLock = nullptr;
#else
static int gLock = -1;
#endif

static bool lockUpdates()
{
#ifdef _WIN32
    if(gLock)
        return true;
    // Paso UPD5: one name for each folder: a server that waits to update must not stop a player in another folder
    const size_t folder = std::hash<std::wstring>()(exePath().parent_path().wstring());
    HANDLE lock = CreateMutexW(nullptr, FALSE, (L"NetGeniusUpdate" + std::to_wstring(folder)).c_str());
    if(lock && GetLastError() == ERROR_ALREADY_EXISTS)
    {
        CloseHandle(lock);
        lock = nullptr;
    }
    gLock = lock;
    return gLock != nullptr;
#else
    if(gLock >= 0)
        return true;
    gLock = open(exePath().parent_path().c_str(), O_RDONLY | O_CLOEXEC);
    if(gLock >= 0 && flock(gLock, LOCK_EX | LOCK_NB) != 0)
    {
        close(gLock);
        gLock = -1;
    }
    return gLock >= 0;
#endif
}

static void unlockUpdates()
{
#ifdef _WIN32
    if(gLock)
        CloseHandle(gLock);
    gLock = nullptr;
#else
    if(gLock >= 0)
        close(gLock);
    gLock = -1;
#endif
}

void Update_SetServer()
{
    gServer = true;
#if defined(__linux__) && defined(__x86_64__) && !defined(ANDROID)
    // Only the download of the releases has its libraries in lib: do not touch a NetGenius built from source
    std::error_code ec;
    gCanInstall = fs::is_directory(exePath().parent_path() / "lib", ec);
#endif
}

std::string Update_CleanUp()
{
    std::error_code ec;
    if(!fs::exists(updateDir(), ec) || !lockUpdates())
        return "";

    fs::remove_all(updateDir() / "new", ec);
    fs::remove_all(updateDir() / "old", ec);

    if(readLast() != NETGENIUS_VERSION)
    {
        // If there is a last.txt, that update did not work: Update_CanInstall needs to know it
        fs::remove(updateDir(), ec);   // only if it is empty
        return "";
    }

    fs::remove(lastFile(), ec);
    fs::remove(updateDir(), ec);   // only if it is empty
    return NETGENIUS_VERSION;
}

bool Update_CanInstall(const std::string &version)
{
    if(!gCanInstall || exePath().filename() != fs::path(EXE_NAME) || !lockUpdates() || readLast() == version)
        return false;

    std::error_code ec;
    fs::remove_all(updateDir() / "new", ec);
    fs::create_directories(updateDir() / "new", ec);
    if(ec)
        return false;

    // Can we really write here? (for example not in "Program Files")
    const auto test = updateDir() / "new" / "test";
    {
        std::ofstream file(test);
        file << "test";
        if(!file.flush())
            return false;
    }
    return fs::remove(test, ec);
}


// ---------- SHA-256 (FIPS 180-4) ----------

std::string Update_Sha256(const std::string &data)
{
    static const uint32_t K[64] = {
        0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
        0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
        0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
        0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
        0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
        0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
        0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
        0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2 };
    uint32_t h[8] = { 0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19 };

    const auto rot = [](const uint32_t x, const int n) { return (x >> n) | (x << (32 - n)); };

    const auto block = [&](const unsigned char *p)
    {
        uint32_t w[64];
        for(int i = 0; i < 16; i++)
            w[i] = uint32_t(p[i*4]) << 24 | uint32_t(p[i*4+1]) << 16 | uint32_t(p[i*4+2]) << 8 | p[i*4+3];
        for(int i = 16; i < 64; i++)
            w[i] = w[i-16] + (rot(w[i-15],7) ^ rot(w[i-15],18) ^ (w[i-15] >> 3)) +
                   w[i-7]  + (rot(w[i-2],17) ^ rot(w[i-2],19)  ^ (w[i-2] >> 10));

        uint32_t s[8];
        std::memcpy(s, h, sizeof(s));
        for(int i = 0; i < 64; i++)
        {
            const uint32_t t1 = s[7] + (rot(s[4],6) ^ rot(s[4],11) ^ rot(s[4],25)) +
                                ((s[4] & s[5]) ^ (~s[4] & s[6])) + K[i] + w[i];
            const uint32_t t2 = (rot(s[0],2) ^ rot(s[0],13) ^ rot(s[0],22)) +
                                ((s[0] & s[1]) ^ (s[0] & s[2]) ^ (s[1] & s[2]));
            for(int j = 7; j > 0; j--)
                s[j] = s[j-1];
            s[4] += t1;
            s[0] = t1 + t2;
        }
        for(int i = 0; i < 8; i++)
            h[i] += s[i];
    };

    const auto *bytes = reinterpret_cast<const unsigned char*>(data.data());
    const size_t whole = data.size() / 64;
    for(size_t i = 0; i < whole; i++)
        block(bytes + i*64);

    // The end: the rest of the data, a bit 1, zeros, and the size in bits
    std::string tail = data.substr(whole*64);
    tail += char(0x80);
    while(tail.size() % 64 != 56)
        tail += char(0);
    const uint64_t bits = uint64_t(data.size()) * 8;
    for(int i = 7; i >= 0; i--)
        tail += char((bits >> (i*8)) & 0xFF);
    for(size_t i = 0; i < tail.size(); i += 64)
        block(reinterpret_cast<const unsigned char*>(tail.data()) + i);

    std::string text;
    for(const uint32_t v : h)
    {
        char hex[9];
        std::snprintf(hex, sizeof(hex), "%08x", v);
        text += hex;
    }
    return text;
}


// ---------- Unpacking ----------

// Little numbers of the zip format. Reading outside of the file gives 0
static uint32_t readNumber(const std::string &data, const size_t pos, const int bytes)
{
    if(pos > data.size() || data.size() - pos < size_t(bytes))
        return 0;
    uint32_t value = 0;
    for(int i = bytes - 1; i >= 0; i--)
        value = value << 8 | static_cast<unsigned char>(data[pos + size_t(i)]);
    return value;
}

static bool hasMark(const std::string &data, const size_t pos, const char *mark)
{
    return pos < data.size() && data.compare(pos, 4, mark) == 0;
}

// A name that stays inside of our folder
static bool isSafeName(const std::string &name)
{
    if(name.empty() || name[0] == '/')
        return false;
    for(const char c : name)
        if(c == '\\' || c == ':' || static_cast<unsigned char>(c) < 32)
            return false;
    return ("/" + name + "/").find("/../") == std::string::npos;
}

static bool inflateFile(const std::string &zip, const size_t pos, const uint32_t packed,
                        const uint32_t method, std::string &out)
{
    if(method == 0)
    {
        if(packed != out.size())
            return false;
        out.assign(zip, pos, packed);
        return true;
    }
    if(method != 8)
        return false;

    unsigned char nothing = 0;   // zlib wants an address also for an empty file
    z_stream z;
    std::memset(&z, 0, sizeof(z));
    if(inflateInit2(&z, -MAX_WBITS) != Z_OK)
        return false;
    z.next_in = reinterpret_cast<Bytef*>(const_cast<char*>(zip.data() + pos));
    z.avail_in = packed;
    z.next_out = out.empty() ? &nothing : reinterpret_cast<Bytef*>(&out[0]);
    z.avail_out = uInt(out.size());
    const int res = inflate(&z, Z_FINISH);
    const bool ok = (res == Z_STREAM_END && z.total_out == out.size());
    inflateEnd(&z);
    return ok;
}

// Everything is inside of a folder, like NetGenius-1.0: leave it out. False: this is not one of our downloads
static bool withoutFolder(std::string &name)
{
    if(!isSafeName(name))
        return false;
    const size_t slash = name.find('/');
    if(slash == name.npos)
        return false;
    name.erase(0, slash + 1);
    return true;
}

static bool writeFile(const fs::path &path, const char *data, const size_t size)
{
    std::error_code ec;
    fs::create_directories(path.parent_path(), ec);
    std::ofstream file(path, std::ios::binary);
    file.write(data, std::streamsize(size));
    file.close();
    return bool(file);
}

#ifdef _WIN32

static bool unpackFiles(const std::string &zip, const fs::path &dest, std::string &error)
{

    // The list of files is at the end
    size_t end = zip.rfind("PK\5\6");
    if(end == zip.npos)
        return false;
    const uint32_t count = readNumber(zip, end + 10, 2);
    size_t pos = readNumber(zip, end + 16, 4);

    uint64_t total = 0;

    for(uint32_t i = 0; i < count; i++)
    {
        if(!hasMark(zip, pos, "PK\1\2"))
            return false;
        const uint32_t method   = readNumber(zip, pos + 10, 2);
        const uint32_t crc      = readNumber(zip, pos + 16, 4);
        const uint32_t packed   = readNumber(zip, pos + 20, 4);
        const uint32_t unpacked = readNumber(zip, pos + 24, 4);
        const uint32_t nameSize = readNumber(zip, pos + 28, 2);
        const size_t local      = readNumber(zip, pos + 42, 4);
        if(zip.size() - pos < 46 + size_t(nameSize))
            return false;
        std::string name = zip.substr(pos + 46, nameSize);
        pos += 46 + size_t(nameSize) + readNumber(zip, pos + 30, 2) + readNumber(zip, pos + 32, 2);
        if(pos > zip.size())
            return false;

        if(!withoutFolder(name))
            return false;
        if(name.empty() || name.back() == '/')
            continue;   // a folder

        total += unpacked;
        if(total > MAX_UNPACKED || !hasMark(zip, local, "PK\3\4"))
            return false;
        const size_t data = local + 30 + readNumber(zip, local + 26, 2) + readNumber(zip, local + 28, 2);
        if(data > zip.size() || zip.size() - data < packed)
            return false;

        std::string contents(unpacked, 0);
        if(!inflateFile(zip, data, packed, method, contents) ||
           crc32(0, reinterpret_cast<const Bytef*>(contents.data()), uInt(contents.size())) != crc)
            return false;

        if(!writeFile(dest / fs::path(name), contents.data(), contents.size()))
        {
            error = "the files can't be written";
            return false;
        }
    }
    return true;
}

#else

// Paso UPD5: the download for Linux is a tar.gz
static bool gunzip(const std::string &packed, std::string &out)
{
    z_stream z;
    std::memset(&z, 0, sizeof(z));
    if(inflateInit2(&z, 16 + MAX_WBITS) != Z_OK)   // 16 = gzip
        return false;
    z.next_in = reinterpret_cast<Bytef*>(const_cast<char*>(packed.data()));
    z.avail_in = uInt(packed.size());

    std::vector<char> part(1024*1024);
    int res = Z_OK;
    while(res == Z_OK && out.size() <= MAX_UNPACKED)
    {
        z.next_out = reinterpret_cast<Bytef*>(part.data());
        z.avail_out = uInt(part.size());
        res = inflate(&z, Z_NO_FLUSH);
        out.append(part.data(), part.size() - z.avail_out);
    }
    inflateEnd(&z);
    return res == Z_STREAM_END;   // it checks the CRC too
}

// Numbers of the tar format are texts in octal. False if it is not one
static bool readOctal(const char *text, const size_t size, uint64_t &value)
{
    value = 0;
    size_t i = 0;
    while(i < size && text[i] == ' ')
        i++;
    for(; i < size && text[i] >= '0' && text[i] <= '7'; i++)
        value = value*8 + uint64_t(text[i] - '0');
    return i == size || text[i] == 0 || text[i] == ' ';
}

static bool unpackFiles(const std::string &packed, const fs::path &dest, std::string &error)
{
    static const size_t BLOCK = 512;
    std::string tar;
    if(!gunzip(packed, tar))
        return false;

    for(size_t pos = 0; ; )
    {
        if(pos > tar.size() || tar.size() - pos < BLOCK)
            return false;   // the end mark is missing
        const char *head = tar.data() + pos;
        if(head[0] == 0)
            return true;    // the end

        // Every head has the sum of its own bytes, with spaces in the place of the sum
        uint64_t sum = 0, size = 0, mode = 0;
        uint64_t real = 0;
        for(size_t i = 0; i < BLOCK; i++)
            real += (i >= 148 && i < 156) ? ' ' : static_cast<unsigned char>(head[i]);
        if(!readOctal(head + 148, 8, sum) || sum != real ||
           !readOctal(head + 124, 12, size) || !readOctal(head + 100, 8, mode))
            return false;

        pos += BLOCK;
        if(tar.size() - pos < size)
            return false;
        const char *data = tar.data() + pos;
        pos += size_t((size + BLOCK - 1) / BLOCK * BLOCK);

        const char kind = head[156];
        if(kind == 'x' || kind == 'g')
        {
            // Extra data of the next file, like its exact time. We do not need it, but it could also change the name
            const std::string extra(data, size_t(size));
            if(extra.find(" path=") != extra.npos || extra.find(" size=") != extra.npos)
                return false;
            continue;
        }

        std::string name(head, strnlen(head, 100));
        const std::string prefix(head + 345, strnlen(head + 345, 155));
        if(!prefix.empty() && std::memcmp(head + 257, "ustar", 6) == 0)
            name = prefix + "/" + name;

        if(kind == '5')
            continue;   // a folder
        if((kind != '0' && kind != 0) || !withoutFolder(name) || name.empty())
            return false;   // there are only files: no links

        const auto path = dest / name;
        std::error_code ec;
        if(writeFile(path, data, size_t(size)))
            fs::permissions(path, fs::perms(mode & 0777) | fs::perms::owner_read | fs::perms::owner_write, ec);
        else
            ec = std::make_error_code(std::errc::io_error);
        if(ec)
        {
            error = "the files can't be written";
            return false;
        }
    }
}

#endif

bool Update_Unpack(const std::string &zip, const std::string &sha256, std::string &error)
{
    if(sha256.size() != 64 || Update_Sha256(zip) != sha256)
    {
        error = "the download is damaged";
        return false;
    }

    const auto dest = updateDir() / "new";
    error = "the download can't be read";
    if(!unpackFiles(zip, dest, error))
        return false;

    std::error_code ec;
    if(!fs::is_regular_file(dest / EXE_NAME, ec))
    {
        error = std::string(EXE_NAME) + " is not in the download";
        return false;
    }
    error.clear();
    return true;
}


// ---------- Installing ----------

// An antivirus can hold a new file for a moment: try again for two seconds
static bool moveFile(const fs::path &from, const fs::path &to)
{
    std::error_code ec;
    fs::create_directories(to.parent_path(), ec);
    for(int i = 0; i < 20; i++)
    {
        fs::rename(from, to, ec);
        if(!ec)
            return true;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    return false;
}

static bool swapFiles(const fs::path &home)
{
    const auto fresh = updateDir() / "new";
    const auto old   = updateDir() / "old";

    std::error_code ec;
    fs::remove_all(old, ec);

    std::vector<fs::path> names;
    for(fs::recursive_directory_iterator it(fresh, ec), stop; !ec && it != stop; it.increment(ec))
        if(it->is_regular_file(ec))
            names.push_back(it->path().lexically_relative(fresh));
    if(ec || names.empty())
        return false;

    std::vector< std::pair<fs::path, fs::path> > done;   // from, to
    bool ok = true;

    for(const auto &name : names)
    {
        const auto target = home / name;
        if(fs::exists(target, ec))
        {
            if(name == fs::path(KEEP_FILE))
                continue;
            ok = moveFile(target, old / name);
            if(!ok)
                break;
            done.emplace_back(target, old / name);
        }
        ok = moveFile(fresh / name, target);
        if(!ok)
            break;
        done.emplace_back(fresh / name, target);
    }

    if(!ok)   // everything back to its place
        for(auto it = done.rbegin(); it != done.rend(); ++it)
            moveFile(it->second, it->first);

    return ok;
}

void Update_InstallOnExit(const std::string &version)
{
    gInstallVersion = version;
}

void Update_OpenAgain(const bool sameArguments)
{
    gOpenAgain = true;
    gSameArguments = sameArguments;
}

int Update_FinishOnExit()
{
    if(gInstallVersion.empty() || (gServer && !gOpenAgain))
        return 0;

    const auto &exe = exePath();

    // Written before: if this fails, or if the new version has a wrong number, it is not tried again and again
    bool written = false;
    {
        std::ofstream file(lastFile());
        file << gInstallVersion << "\n";
        written = bool(file.flush());
    }

    if(written)
        swapFiles(exe.parent_path());
    gInstallVersion.clear();
    unlockUpdates();

    if(!gOpenAgain)
        return 0;

    // Paso UPD5: startserver.bat and startserver.sh are waiting for us: they open the new version
    if(gServer && std::getenv("NETGENIUS_RESTART"))
        return EXIT_UPDATED;

#ifdef _WIN32
    std::wstring args = gSameArguments ? std::wstring(GetCommandLineW()) : L"\"" + exe.wstring() + L"\"";
    STARTUPINFOW info;
    std::memset(&info, 0, sizeof(info));
    info.cb = sizeof(info);
    PROCESS_INFORMATION process;
    if(CreateProcessW(exe.c_str(), &args[0], nullptr, nullptr, FALSE,
                      gServer ? CREATE_NEW_CONSOLE : 0, nullptr, nullptr, &info, &process))
    {
        CloseHandle(process.hThread);
        CloseHandle(process.hProcess);
    }
#else
    std::error_code ec;
    fs::permissions(exe, fs::perms::owner_exec, fs::perm_options::add, ec);

    std::vector<std::string> args;
    std::ifstream file("/proc/self/cmdline", std::ios::binary);
    for(std::string arg; std::getline(file, arg, '\0'); )
        args.push_back(arg);
    if(args.empty() || !gSameArguments)
        args.assign(1, exe.string());

    std::vector<char*> list;
    for(auto &arg : args)
        list.push_back(&arg[0]);
    list.push_back(nullptr);
    execv(exe.c_str(), list.data());
#endif
    return 0;
}
