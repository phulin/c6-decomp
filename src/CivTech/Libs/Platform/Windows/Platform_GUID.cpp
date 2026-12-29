#include "Reconstruction/src/Platform/GUID.hpp"
#include "CivTech/Libs/Platform/Common/Platform_String.h"
#include <cstring>

extern "C" __declspec(dllimport) long __stdcall CoCreateGuid(Types::guid_t*);

namespace Platform {

void ClearGUID(Types::guid_t& id) {
    std::memset(&id, 0, sizeof(id));
}

void CreateGUID(Types::guid_t& id) {
    Types::guid_t value;
    ::CoCreateGuid(&value);
    id = value;
}

bool IsEmptyGUID(const Types::guid_t& id) {
    std::uint32_t first, last;
    std::memcpy(&first, id.data4, sizeof(first));
    std::memcpy(&last, id.data4 + 4, sizeof(last));
    return !id.data1 && !id.data2 && !id.data3 && !first && !last;
}

const char* GUIDToString(char* dest, unsigned size, const Types::guid_t& id, bool hyphens) {
    if (hyphens) {
        Platform::snprintf(dest, size, "%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X",
            id.data1, id.data2, id.data3, id.data4[0], id.data4[1], id.data4[2], id.data4[3],
            id.data4[4], id.data4[5], id.data4[6], id.data4[7]);
    } else {
        Platform::snprintf(dest, size, "%08X%04X%04X%02X%02X%02X%02X%02X%02X%02X%02X",
            id.data1, id.data2, id.data3, id.data4[0], id.data4[1], id.data4[2], id.data4[3],
            id.data4[4], id.data4[5], id.data4[6], id.data4[7]);
    }
    return dest;
}

// XP2 skips separators before each field and accepts a single final hex digit.
template<class T>
static bool ReadGUIDField(const char* text, unsigned length, unsigned& pos, T& value) {
    while (pos < length && (text[pos] == '{' || text[pos] == '-' || text[pos] == ' ')) ++pos;
    value = 0;
    if (pos >= length) return false;
    for (unsigned i = 0; i < sizeof(T) * 2 && pos < length; ++i) {
        const char c = text[pos++];
        int digit;
        if (c >= '0' && c <= '9') digit = c - '0';
        else if (c >= 'a' && c <= 'f') digit = c - 'a' + 10;
        else if (c >= 'A' && c <= 'F') digit = c - 'A' + 10;
        else return false;
        value = static_cast<T>((value << 4) + digit);
    }
    return true;
}

bool StringToGUID(Types::guid_t* result, const char* text, unsigned length) {
    if (!text) return false;
    Types::guid_t id;
    unsigned pos = 0;
    if (!ReadGUIDField(text, length, pos, id.data1) ||
        !ReadGUIDField(text, length, pos, id.data2) ||
        !ReadGUIDField(text, length, pos, id.data3)) return false;
    for (auto& byte : id.data4)
        if (!ReadGUIDField(text, length, pos, byte)) return false;
    if (result) *result = id;
    return true;
}

bool StringToGUID(Types::guid_t* result, const char* text) {
    if (text) return StringToGUID(result, text, static_cast<unsigned>(Platform::strlen(text)));
    return false;
}

Types::guid_t StringToGUID(const char* text) {
    Types::guid_t id;
    if (!StringToGUID(&id, text)) ClearGUID(id);
    return id;
}

} // namespace Platform
