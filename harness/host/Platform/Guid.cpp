#include <cstddef>
#include <cstring>

#include "Types/guid_t.hpp"

extern "C" int CoCreateGuid(Types::guid_t* guid);

namespace Platform {
int snprintf(char* destination, std::size_t size, const char* format, ...);

// Linux Civ6 VA 0x3c3c34c
char* GUIDToString(char* text, unsigned size, const Types::guid_t& guid, bool dashes) {
    if (dashes)
        Platform::snprintf(text, size, "%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X", guid.data1, guid.data2, guid.data3,
                           guid.data4[0], guid.data4[1], guid.data4[2], guid.data4[3], guid.data4[4], guid.data4[5], guid.data4[6], guid.data4[7]);
    else
        Platform::snprintf(text, size, "%08X%04X%04X%02X%02X%02X%02X%02X%02X%02X%02X", guid.data1, guid.data2, guid.data3,
                           guid.data4[0], guid.data4[1], guid.data4[2], guid.data4[3], guid.data4[4], guid.data4[5], guid.data4[6], guid.data4[7]);
    return text;
}

// Linux Civ6 VA 0x3c3c6d1
void ClearGUID(Types::guid_t& guid) { std::memset(&guid, 0, sizeof(guid)); }

// Linux Civ6 VA 0x3c3c6d8
bool IsEmptyGUID(const Types::guid_t& guid) {
    return guid.data1 == 0 && guid.data2 == 0 && guid.data3 == 0 && reinterpret_cast<const unsigned*>(guid.data4)[0] == 0
        && reinterpret_cast<const unsigned*>(guid.data4)[1] == 0;
}

// Linux Civ6 VA 0x3c44a98
void CreateGUID(Types::guid_t& guid) {
    Types::guid_t created;
    CoCreateGuid(&created);
    guid = created;
}

static inline bool IsSeparator(char character) { return character == ' ' || character == '{' || character == '-'; }

static inline void SkipSeparators(const char* text, unsigned length, unsigned& at) {
    unsigned next = at;
    while (next < length && IsSeparator(text[next])) ++next;
    at = next;
}

template<class T>
static bool ReadHex(const char* text, unsigned length, unsigned& at, T& value) {
    SkipSeparators(text, length, at);
    value = 0;
    if (at >= length) return false;
    int digit = sizeof(T) * 2;
    do {
        const char character = text[at];
        T number;
        if (character >= '0' && character <= '9') number = character - '0';
        else if (character >= 'a' && character <= 'f') number = character - 'a' + 10;
        else if (character >= 'A' && character <= 'F') number = character - 'A' + 10;
        else return false;
        value = (value << 4) + number;
        ++at;
    } while (at < length && --digit);
    return true;
}

// Linux Civ6 VA 0x3c3c3fb
bool StringToGUID(Types::guid_t* guid, const char* text, unsigned length) {
    if (text) {
        Types::guid_t result;
        unsigned at = 0;
        if (ReadHex(text, length, at, result.data1) && ReadHex(text, length, at, result.data2) && ReadHex(text, length, at, result.data3)) {
            for (unsigned i = 0; i < 8; ++i)
                if (!ReadHex(text, length, at, result.data4[i])) return false;
            if (guid) *guid = result;
            return true;
        }
    }
    return false;
}

// Linux Civ6 VA 0x3c3c65a
bool StringToGUID(Types::guid_t* guid, const char* text) {
    if (!text) return false;
    return StringToGUID(guid, text, static_cast<unsigned>(std::strlen(text)));
}

// Linux Civ6 VA 0x3c3c68f
Types::guid_t StringToGUID(const char* text) {
    Types::guid_t guid;
    if (!text || !StringToGUID(&guid, text, static_cast<unsigned>(std::strlen(text)))) std::memset(&guid, 0, sizeof(guid));
    return guid;
}

} // namespace Platform
