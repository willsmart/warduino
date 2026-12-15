/**
 * @file wstringqueue.hpp
 * @author Will Smart
 * @brief Memory usage and allocation optimized queue buffer allowing chars to go in and full zt strings to come out.
 * @version 0.1
 * @date 2026-12-15
 *
 * @copyright Copyright (c) 2026
 *
 * Hand crafted, very much LGTM, but not conclusively checked and quite possibly a smidge dodge.
 * TODO! grab some popcorn and triple-check for validity
 * TODO also this code is ugly
 */

#pragma once
template <uint16_t BufferLen>
class WStringQueue
{
public:
    char sendBuffer[BufferLen];
    uint16_t sendBufferIn = 0, sendBufferOut = 0;

    bool enqueueString(const char *pc, const uint16_t maxLen, bool zt = true)
    {
        const uint16_t len = strnlen(pc, maxLen), nchar = len + (zt ? 1 : 0);
        if (nchar > ((sendBufferOut + BufferLen - (sendBufferIn + 1)) % BufferLen))
            return false;
        uint16_t len1 = len < BufferLen - sendBufferIn ? len : BufferLen - sendBufferIn;
        memcpy(sendBuffer + sendBufferIn, pc, len1);
        if (len1 < len)
            memcpy(sendBuffer, pc + len1, len - len1);
        if (zt)
            sendBuffer[(sendBufferIn + len) % BufferLen] = 0;
        sendBufferIn = (sendBufferIn + nchar) % BufferLen;
        return true;
    }

    HostComms hostComms;

    uint16_t dequeueString(char *buf, uint16_t bufSize)
    {
        uint16_t wrappedReadableLen = (sendBufferIn + BufferLen - sendBufferOut) % BufferLen,
                 readableLen = bufSize - 1 < wrappedReadableLen ? bufSize - 1 : wrappedReadableLen,
                 readableLen1 = readableLen < BufferLen - sendBufferOut ? readableLen : BufferLen - sendBufferOut,
                 readableLen2 = readableLen - readableLen1;
        const char *zpc1 = (const char *)memchr(sendBuffer + sendBufferOut, 0, readableLen1);
        uint16_t readLen1 = (zpc1 ? uint16_t(zpc1 - (sendBuffer + sendBufferOut)) : readableLen1);
        memcpy(buf, sendBuffer + sendBufferOut, readLen1);
        if (zpc1 || !readableLen2)
        {
            buf[readLen1] = 0;
            sendBufferOut = (sendBufferOut + readLen1) % BufferLen;
            while (sendBufferOut != sendBufferIn && sendBuffer[sendBufferOut] == 0)
                sendBufferOut = (sendBufferOut + 1) % BufferLen;
            return readLen1;
        }

        const char *zpc2 = (const char *)memchr(sendBuffer, 0, readableLen2);
        uint16_t readLen2 = (zpc2 ? uint16_t(zpc2 - sendBuffer) : readableLen2);
        memcpy(buf + readLen1, sendBuffer, readLen2);
        buf[readLen1 + readLen2] = 0;
        sendBufferOut = (sendBufferOut + readLen1 + readLen2) % BufferLen;
        while (sendBufferOut != sendBufferIn && sendBuffer[sendBufferOut] == 0)
            sendBufferOut = (sendBufferOut + 1) % BufferLen;
        return readLen1 + readLen2;
    }
};
