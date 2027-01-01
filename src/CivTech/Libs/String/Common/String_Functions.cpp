#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace String {

template<class CharType>
static int Find(const CharType* text, const CharType* pattern) {
    const CharType* found = Platform::strstr(text, pattern);
    return found ? static_cast<int>(found - text) : -1;
}

template<class CharType>
static std::size_t CountOccurrences(const CharType* text, const CharType* pattern) {
    const std::size_t patternLength = Length(pattern);
    std::size_t count = 0;
    for (const CharType* found = Platform::strstr(text, pattern); found;
         found = Platform::strstr(found + patternLength, pattern))
        ++count;
    return count;
}

// Windows XP2 RVA 0x993fd0. Returns false when the buffer is too small and the text was cut.
template<class CharType>
static bool ReplaceInBuffer(CharType* buffer, std::size_t size, const CharType* oldText, const CharType* newText) {
    if (!oldText || !*oldText) return true;

    int position = Find(buffer, oldText);
    if (position == -1) return true;

    const std::size_t oldLength = Length(oldText);
    const std::size_t newLength = newText ? Length(newText) : 0;
    if (newLength == 0) {
        do {
            buffer += position;
            const CharType* rest = buffer + oldLength;
            Platform::memmove(buffer, rest, (Length(rest) + 1) * sizeof(CharType));
            position = Find(buffer, oldText);
        } while (position != -1);
    } else if (oldLength == newLength) {
        do {
            buffer += position;
            Platform::memcpy(buffer, newText, newLength * sizeof(CharType));
            buffer += newLength;
            position = Find(buffer, oldText);
        } while (position != -1);
    } else if (oldLength > newLength) {
        do {
            buffer += position;
            Platform::memcpy(buffer, newText, newLength * sizeof(CharType));
            const CharType* rest = buffer + oldLength;
            buffer += newLength;
            Platform::memmove(buffer, rest, (Length(rest) + 1) * sizeof(CharType));
            position = Find(buffer, oldText);
        } while (position != -1);
    } else {
        const std::size_t count = CountOccurrences(buffer, oldText);
        if (Length(buffer) + count * (newLength - oldLength) < size) {
            do {
                buffer += position;
                const CharType* rest = buffer + oldLength;
                Platform::memmove(buffer + newLength, rest, (Length(rest) + 1) * sizeof(CharType));
                Platform::memcpy(buffer, newText, newLength * sizeof(CharType));
                buffer += newLength;
                position = Find(buffer, oldText);
            } while (position != -1);
        } else {
            CharType* current = buffer;
            do {
                current += position;
                const CharType* rest = current + oldLength;
                const std::size_t restLength = Length(rest);
                const std::size_t available = size - static_cast<int>(current - buffer);
                if (newLength > available) {
                    Platform::memcpy(current, newText, available * sizeof(CharType));
                    break;
                }
                if (restLength + newLength > available) {
                    Platform::memmove(current + newLength, rest, (available - newLength) * sizeof(CharType));
                    Platform::memcpy(current, newText, newLength * sizeof(CharType));
                    break;
                }
                Platform::memmove(current + newLength, rest, (restLength + 1) * sizeof(CharType));
                Platform::memcpy(current, newText, newLength * sizeof(CharType));
                current += newLength;
                position = Find(current, oldText);
            } while (position != -1);
            buffer[size - 1] = 0;
            return false;
        }
    }
    return true;
}

// Windows XP2 RVA 0x994350
const bool Replace(char* buffer, std::size_t size, const char* oldText, const char* newText) {
    return ReplaceInBuffer(buffer, size, oldText, newText);
}

const uint32 Hash(const char* text) {
    if (!text) return 0;
    return Platform::strhash(text, Platform::strlen(text), false);
}

// Linux Civ6 VA 0x3c80cf3
const uint32 Hash(const char* text, size_t length) {
    if (!text && length) return 0;
    return Platform::strhash(text, length, false);
}

} // namespace String
