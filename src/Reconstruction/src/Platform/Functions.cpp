#include "CivTech/Libs/Platform/Common/Platform_dprintf.parts/DebugPrint.inl"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "au/Platform/Functions.cpp.h"

#ifdef _MSC_VER
#include "Reconstruction/src/Platform/GUID.hpp"
#include "Reconstruction/src/Platform/StringLength.inl"
#include "Reconstruction/src/Platform/String.hpp"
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

#include "CivTech/Libs/Platform/Windows/Platform_CriticalSection.h"
#include "Reconstruction/src/Platform/Host.hpp"
#include "Reconstruction/src/Platform/Logging.hpp"

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

namespace Platform {

// XP2 uses the first bytes of its portable lock storage for the Win32 lock.
static_assert(sizeof(CRITICAL_SECTION) <= sizeof(CriticalSection), "critical section storage");
static_assert(alignof(CRITICAL_SECTION) <= alignof(CriticalSection), "critical section alignment");

CriticalSection::CriticalSection() {
    ::InitializeCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(m_Data));
}

CriticalSection::~CriticalSection() {
    ::DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(m_Data));
}

void CriticalSection::Enter() {
    ::EnterCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(m_Data));
}

void CriticalSection::Leave() {
    ::LeaveCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(m_Data));
}

bool CriticalSection::Try() {
    return ::TryEnterCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(m_Data)) != 0;
}

// Windows XP2 0x993550 resolves exports of the main executable.
__declspec(noinline) HostFunction GetProcAddress(const char* name) {
    return reinterpret_cast<HostFunction>(::GetProcAddress(::GetModuleHandleA(nullptr), name));
}

static std::atomic<decltype(&GetLoggingOptions)> loggingOptions{nullptr};
using LogCallback = decltype(&LogEvent);
static std::atomic<LogCallback (*)()> getLogCallback{nullptr};

void GetLoggingOptions(std::uint64_t& enabled, std::uint64_t& options) {
    auto get = ResolveHostFunction(loggingOptions, "EXP_GetLoggingOptions");
    if (!get) {
        enabled = 1;
        options = 1;
        return;
    }
    get(enabled, options);
}

void LogEvent(const wchar_t* channel, const char* message, unsigned int length) {
    auto get = ResolveHostFunction(getLogCallback, "EXP_GetLogEventCallback");
    get()(channel, message, length);
}

} // namespace Platform

namespace Telemetry {

// XP2 0x9947a0 caches the session ID returned by the host, retrying on zero.
static std::atomic<std::uint64_t> sessionHash{0};

std::uint64_t GetSessionHash() {
    const auto hash = sessionHash.load(std::memory_order_relaxed);
    if (hash) return hash;
    auto get = reinterpret_cast<decltype(&GetSessionHash)>(
        Platform::GetProcAddress("EXP_GetTelemetrySessionHash"));
    if (get) {
        const auto value = get();
        sessionHash.store(value, std::memory_order_relaxed);
        return value;
    }
    return sessionHash.load(std::memory_order_relaxed);
}

} // namespace Telemetry
#endif
