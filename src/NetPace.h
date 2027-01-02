#ifndef NETPACE_H
#define NETPACE_H

#include <cstddef>
#include <cstdint>

// Paso DL1: how fast the server sends files to one player.
// Before, it sent up to 480 KB/s whatever the connection: a relay with a limit threw most of it away, and the
// player was disconnected. Now it starts gently and speeds up while everything arrives well. If something gets
// lost, or the ping goes up (the connection is full), it slows down. A good direct connection still goes fast.
struct NetPace
{
    static const uint32_t PIECE = 1000;        // bytes of file in each message
    static const uint32_t LOWEST = 2 * PIECE;  // never slower than this, so the download always moves
    static const uint32_t HIGHEST = 48 * PIECE;

    uint32_t connection = 0;        // whose numbers these are (a new player starts from zero)
    uint32_t window = 8 * PIECE;    // how many bytes may be on their way at the same time
    uint32_t lastLost = 0;
    uint32_t bestPing = 0;
    uint32_t changedAt = 0;

    // How many pieces may be sent now.
    // onTheWay = bytes sent and not confirmed yet, lost = ENet's count of lost packets (it goes back to 0 sometimes)
    int piecesNow(uint32_t connectID, uint32_t onTheWay, uint32_t lost, uint32_t ping, uint32_t now)
    {
        if (connection != connectID)
        {
            *this = NetPace();
            connection = connectID;
            lastLost = lost;
            changedAt = now;
        }
        if (ping < 1)
            ping = 1;
        if (bestPing == 0 || ping < bestPing)
            bestPing = ping;

        const bool someLost = (lost > lastLost) || (lost < lastLost && lost > 0);
        const bool full = someLost || ping > bestPing + bestPing / 2 + 40;
        // One change per round trip: the result of the last change must be seen first
        if (now - changedAt >= ping)
        {
            lastLost = lost;
            if (full)
            {
                window = (window / 2 > LOWEST) ? window / 2 : LOWEST;
                changedAt = now + ping;   // and one more round trip to recover
            }
            else if (onTheWay + PIECE >= window / 2)   // faster only if we really use it
            {
                window = (window + PIECE < HIGHEST) ? window + PIECE : HIGHEST;
                changedAt = now;
            }
        }
        return (onTheWay >= window) ? 0 : (int)((window - onTheWay + PIECE - 1) / PIECE);
    }
};

#endif
