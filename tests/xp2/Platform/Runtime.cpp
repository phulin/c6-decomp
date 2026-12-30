#include "CivTech/Libs/Platform/Common/Platform_Time.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Common/Platform_Log.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_String.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include <cassert>
#include <cerrno>
#include <cstring>
#include <ctime>

namespace Platform {
void* memcpy(void*, const void*, std::size_t);
void* memmove(void*, const void*, std::size_t);
int memcmp(const void*, const void*, std::size_t);
int stricmp(const char*, const char*);
int strnicmp(const char*, const char*, std::size_t);
}

static void checkUTF16() {
    using namespace Platform::Details;
    char16_t text[8] = u"hello";
    assert(Platform::strlen(text) == 5);
    assert(impl_tolower(u'A') == u'a');
    assert(impl_stricmp(text, u"HeLLo") == 0);
    assert(impl_stricmp(u"abc", u"AB") == 1);
    assert(impl_stricmp(u"A", u"b") == -1);
    char utf8[4]{};
    assert(Platform::wchar_to_multibyte(nullptr, L"\u20ac", 0) == sizeof(utf8));
    assert(Platform::wchar_to_multibyte(utf8, L"\u20ac", 3) == 0);
    assert(Platform::wchar_to_multibyte(utf8, L"\u20ac", sizeof(utf8)) == sizeof(utf8));
    assert(std::strcmp(utf8, "\xe2\x82\xac") == 0);
    assert(impl_strrchr(text, u'l') == text + 3);
    assert(impl_strrchr(text, u'z') == nullptr);
    assert(impl_strcpy(text + 1, text) == text + 1);
    assert(impl_strcmp(text, u"hhello") == 0);
    assert(impl_strcmp(text, u"hhel") == 1);
    assert(impl_strcmp(u"a", u"z") == -1);
    assert(impl_strcpy_s(text, 3, u"abc") == ERANGE && !text[0]);
    assert(impl_strcpy_s(text, 0, u"") == EINVAL);
    assert(impl_strcpy_s(text, 4, u"abc") == 0 && impl_strcmp(text, u"abc") == 0);
    assert(impl_strncpy_s(text, 3, u"abc", _TRUNCATE) == STRUNCATE);
    assert(impl_strcmp(text, u"ab") == 0);
    assert(impl_strncpy_s(text, 3, u"abc", 3) == ERANGE && !text[0]);
    assert(impl_strncpy_s(text, 3, u"abc", 2) == 0 && impl_strcmp(text, u"ab") == 0);
}

static void checkHashes() {
    assert(String::Hash(nullptr) == 0);
    assert(String::Hash(nullptr, 1) == 0);
    assert(String::Hash(nullptr, 0) == 2166136261u);
    assert(String::Hash("abc") == 0x1a47e90bu);
    assert(String::Hash("abcXYZ", 3) == String::Hash("abc"));
    assert(String::Hash("\xff") == 0xf9f3a14eu);
    assert(Platform::strhash("AbC", 3, true) == String::Hash("abc"));
    assert(Platform::strhash("@AZ[", 4, true) == String::Hash("@az["));
}

static void checkConversions() {
    using namespace Platform;
    constexpr char narrow[] = "A\xc3\xa9\xe2\x82\xac\xf0\x9f\x8c\x8d";
    constexpr char16_t wide[] = u"A\u00e9\u20ac\U0001f30d";
    char bytes[11]{};
    char16_t units[6]{};
    std::size_t length = 0;

    assert(ConvertString(static_cast<char*>(nullptr), 0, wide, 5, &length) == ConvertString_CalcLength);
    assert(length == 10);
    assert(ConvertString(bytes, 11, wide, 5, &length) == ConvertString_OK);
    assert(length == 10 && std::memcmp(bytes, narrow, sizeof(narrow)) == 0);
    assert(ConvertString(bytes, 10, wide, 5, &length) == ConvertString_Partial);
    assert(length == 6 && !bytes[length] && std::memcmp(bytes, narrow, length) == 0);

    assert(ConvertString(static_cast<char16_t*>(nullptr), 0, narrow, 10, &length) == ConvertString_CalcLength);
    assert(length == 4);
    assert(ConvertString(units, 6, narrow, 10, &length) == ConvertString_OK);
    assert(length == 5 && std::memcmp(units, wide, sizeof(wide)) == 0);
    assert(ConvertString(units, 5, narrow, 10, &length) == ConvertString_Partial);
    assert(length == 3 && !units[length] && std::memcmp(units, wide, length * sizeof(char16_t)) == 0);
    assert(ConvertString(units, 6, "A\xf0", 2, &length) == ConvertString_InvalidChar);
    assert(length == 1 && units[0] == u'A' && !units[1]);

    assert(ConvertString(bytes, 0, wide, 5, &length) == ConvertString_Partial);
    assert(length == 0 && bytes[0] == 'A');
    assert(ConvertString(bytes, 11, wide, 5, nullptr) == ConvertString_InvalidArg && !bytes[0]);
    assert(ConvertString(units, 6, static_cast<const char*>(nullptr), 0, &length) == ConvertString_InvalidArg);
    assert(length == 0 && !units[0]);
}

static void checkGUIDs() {
    Types::guid_t id{};
    assert(Platform::IsEmptyGUID(id));
    assert(Platform::StringToGUID(&id, "{01234567-89ab-CDEF-0123-456789aBcDeF}"));
    assert(id.data1 == 0x01234567 && id.data2 == 0x89ab && id.data3 == 0xcdef);
    assert(id.data4[0] == 0x01 && id.data4[7] == 0xef);
    char buffer[37];
    assert(Platform::GUIDToString(buffer, sizeof(buffer), id, true) == buffer);
    assert(std::strcmp(buffer, "01234567-89AB-CDEF-0123-456789ABCDEF") == 0);
    Platform::GUIDToString(buffer, sizeof(buffer), id, false);
    assert(std::strcmp(buffer, "0123456789ABCDEF0123456789ABCDEF") == 0);
    const auto parsed = Platform::StringToGUID(buffer);
    assert(std::memcmp(&id, &parsed, sizeof(id)) == 0);
    assert(!Platform::StringToGUID(&id, "not a guid") && id.data1 == 0x01234567);
    assert(Platform::IsEmptyGUID(Platform::StringToGUID(nullptr)));
    assert(!Platform::StringToGUID(&id, buffer, 30));
    assert(Platform::StringToGUID(&id, buffer, 31) && id.data4[7] == 0xe);
    Platform::ClearGUID(id);
    assert(Platform::IsEmptyGUID(id));
    Platform::CreateGUID(id);
    assert(!Platform::IsEmptyGUID(id));
}

static void checkTime() {
    const auto start = Platform::QueryPlatformCounter();
    assert(Platform::CounterDeltaToSeconds(start, start) == 0);
    assert(Platform::CounterDeltaToSeconds(start, start + 1) > 0);
    assert(Platform::CounterDeltaToSeconds(start + 1, start) < 0);
    const auto before = std::time(nullptr);
    const auto now = Platform::GetSecondsSinceEpoch();
    assert(now >= before && now <= std::time(nullptr));
    Platform::DateTime date;
    Platform::LocalTimeFromEpoch(&date, now);
    std::tm local;
    assert(::localtime_s(&local, &now) == 0);
    assert(date.Year == local.tm_year + 1900 && date.Month == local.tm_mon + 1);
    assert(date.Day == local.tm_mday && date.Hour == local.tm_hour);
    assert(date.Minute == local.tm_min && date.Second == local.tm_sec);
    for (bool utc : {true, false}) {
        const auto first = Platform::GetTime(true, utc);
        const auto fileTime = Platform::GetTime(false, utc);
        const auto last = Platform::GetTime(true, utc);
        const auto milliseconds = (fileTime - 116444736000000000LL) / 10000;
        assert(first <= milliseconds && milliseconds <= last);
        if (utc) assert(first / 1000 >= now && last / 1000 <= std::time(nullptr));
    }
    assert(Platform::QueryPlatformCounter() >= start);
}

int main() {
    checkUTF16();
    checkConversions();
    checkHashes();
    checkGUIDs();
    checkTime();
    assert(Platform::memhash(nullptr, 0) == 0x811c9dc5u);
    assert(Platform::memhash("hello", 5) == 0x4f9f2cabu);
    String::Buffer<6, String::ASCII> buffer;
    assert(buffer.Format("%d %s", 42, "ok"));
    assert(buffer.GetLength() == 5 && std::strcmp(buffer.c_str(), "42 ok") == 0);
    assert(!buffer.Format("%s", "123456"));
    assert(buffer.GetLength() == 5 && std::strcmp(buffer.c_str(), "42 ok") == 0);
    assert(buffer.Format("%s", ""));
    assert(buffer.GetLength() == 0 && buffer.c_str()[0] == 0);

    char text[8]{};
    assert(Platform::memcpy(text, "hello", 6) == text);
    assert(Platform::memmove(text + 1, text, 6) == text + 1);
    assert(Platform::memcmp(text, "hhello", 7) == 0);
    assert(Platform::stricmp(text, "HHELLO") == 0);
    assert(Platform::strnicmp(text, "HHELP", 4) == 0);

    assert(Platform::vscprintf_dargs("%d %s", 42, "ok") == 5);
    assert(Platform::snprintf(text, 6, "%d %s", 42, "ok") == 5);
    assert(std::strcmp(text, "42 ok") == 0);
    assert(Platform::snprintf(text, 5, "%s", "hello") == -1);
    assert(std::strcmp(text, "hell") == 0);
    assert(Platform::snprintf(text, 0, "%s", "test") == -1);
    assert(text[0] == 'h');
}
