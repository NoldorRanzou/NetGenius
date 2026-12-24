// NetCrc.h - File "fingerprint" (CRC32) for Commander Genius Online
#pragma once
#include <cstdint>
#include <cstdio>
#include <cstddef>
#include <string>

// Computes the fingerprint of a block of bytes.
// "crc" lets you keep adding chunks (starts at 0).
inline uint32_t NetCrc_FromBytes(const unsigned char* data, size_t size, uint32_t crc = 0)
{
    crc = ~crc;
    for (size_t i = 0; i < size; i++)
    {
        crc ^= data[i];
        for (int b = 0; b < 8; b++)
            crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u)));
    }
    return ~crc;
}

// Computes the fingerprint of a whole file.
// Returns 0 if the file could not be opened.
inline uint32_t NetCrc_FromFile(const std::string& path)
{
    FILE* f = std::fopen(path.c_str(), "rb");
    if (f == nullptr)
        return 0;

    unsigned char buf[4096];
    uint32_t crc = 0;
    size_t n;
    while ((n = std::fread(buf, 1, sizeof(buf), f)) > 0)
        crc = NetCrc_FromBytes(buf, n, crc);

    std::fclose(f);
    return crc;
}