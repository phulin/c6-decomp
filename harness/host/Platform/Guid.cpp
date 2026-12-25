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

} // namespace Platform
