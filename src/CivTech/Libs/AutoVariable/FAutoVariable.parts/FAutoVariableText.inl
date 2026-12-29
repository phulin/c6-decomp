#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Reconstruction/inc/FGameSyncInterface.hpp"
#include "CivTech/Libs/Platform/Common/Platform_Time.h"
#include "Reconstruction/src/Platform/Logging.hpp"
#include "Reconstruction/src/Platform/String.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_MemoryStreams.h"
#include <Reconstruction/src/Platform/Memory.hpp>
#include "Reconstruction/src/Platform/AllocationSites.hpp"

namespace Platform { int memcmp(const void*, const void*, std::uint64_t); }

// XP2 evaluates the format arguments once more for sizing when timestamps are enabled.
#define LOG_AUTO_VARIABLE(line, ...) do { \
    char szTmp[0x117]; \
    const uint uiMaxBufferSize = sizeof(szTmp); \
    uint uiLen; \
    uint64 globalTimestampEnable = 1; \
    uint64 globalDisplayAssertEnable = 1; \
    Platform::GetLoggingOptions(globalTimestampEnable, globalDisplayAssertEnable); \
    if (globalTimestampEnable) { \
        Platform::DateTime time; \
        Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch()); \
        char szTmp2[0x100]; \
        uiLen = Platform::vscprintf_dargs(__VA_ARGS__); \
        if (uiLen != static_cast<uint>(-1)) { \
        const uint uiTimestampLength = Platform::snprintf( \
            szTmp, 0x17, "[%04d-%02d-%02d %02d:%02d:%02d]\t", \
            time.Year, time.Month, time.Day, time.Hour, time.Minute, time.Second); \
        uint uiTotalLength = uiTimestampLength + uiLen; \
        const uint uiFullLength = uiTotalLength + 1; \
        if (uiTotalLength > uiMaxBufferSize) { \
            const char* const file = Platform::AllocationSites::AutoVariable; \
            char* szHeapTmp = static_cast<char*>(Platform::Malloc(uiFullLength, file, line, 3, 0)); \
            char* szHeapTmp2 = static_cast<char*>(Platform::Malloc(uiFullLength, file, line, 3, 0)); \
            Platform::memset(szHeapTmp, 0, uiFullLength); \
            Platform::memset(szHeapTmp2, 0, uiFullLength); \
            Platform::snprintf(szHeapTmp, uiTotalLength, __VA_ARGS__); \
            Platform::strncat(szHeapTmp2, szTmp, uiTotalLength); \
            Platform::strncat(szHeapTmp2, szHeapTmp, uiTotalLength); \
            Platform::LogEvent(L"net_message_debug.log", szHeapTmp2, uiTotalLength); \
            Platform::Free(szHeapTmp); \
            Platform::Free(szHeapTmp2); \
        } else { \
            Platform::snprintf(szTmp2, sizeof(szTmp2), __VA_ARGS__); \
            Platform::strncat(szTmp, szTmp2, uiMaxBufferSize - uiTimestampLength); \
            Platform::LogEvent(L"net_message_debug.log", szTmp, \
                               uiTotalLength < uiMaxBufferSize ? uiTotalLength : uiMaxBufferSize); \
        } \
        } \
    } else { \
        uiLen = Platform::snprintf(szTmp, uiMaxBufferSize, __VA_ARGS__); \
        Platform::LogEvent(L"net_message_debug.log", szTmp, uiLen); \
    } \
} while (false)

// Reports whether another machine's value equals this one, and logs both when it does not.
// Linux XP2 RVA 0x207e9a0
template<class T, class Owner>
bool FAutoVariable<T, Owner>::compare(::Serialization::IStream& otherValue, const AutoVariableCallStack& callStacks) const {
    bool result = false;
    if (m_owner) {
        T otherVar;
        otherValue >> otherVar;
        Serialization::MemoryOStream& remoteStream = m_owner->GetGameSyncManager()->GetAutoVariableCompareStream();
        Serialization::MemoryOStream& localStream = m_owner->GetGameSyncManager()->GetAutoVariableDataStream();
        localStream.SetOffset(0);
        localStream << m_value;
        remoteStream.SetOffset(0);
        remoteStream << otherVar;
        result = Platform::memcmp(localStream.GetBytes(), remoteStream.GetBytes(), remoteStream.GetOffset()) == 0;
        if (!result) {
            LOG_AUTO_VARIABLE(0x2b3, "%s\r\n", debugDump(callStacks).c_str());
            AutoVariableString localString;
            AutoVariableString remoteString;
            localString << m_value;
            remoteString << otherVar;
            LOG_AUTO_VARIABLE(0x2b9, "local/remote values = {\n%s\n%s\n}\r\n", localString.c_str(), remoteString.c_str());
        }
    }
    return result;
}

// Linux XP2 RVA 0x207f0f0
template<class T, class Owner>
AutoVariableString FAutoVariable<T, Owner>::debugDump(const AutoVariableCallStack& callStacks) const {
    if (m_owner) {
        AutoVariableString result = FAutoVariableBase::debugDump(callStacks);
        // The casts pick the copying operator+, the only one XP2 has.
        using Text = eastl::basic_string<char, eastl::allocator>;
        result += static_cast<const Text&>(static_cast<const Text&>(AutoVariableString("\n")) +
                                           static_cast<const Text&>(m_owner->debugDump(*this))) +
                  static_cast<const Text&>(AutoVariableString("\n"));
        return result;
    }
    return AutoVariableString();
}

// Linux XP2 RVA 0x207f230
template<class T, class Owner>
AutoVariableString FAutoVariable<T, Owner>::toString() const {
    AutoVariableString result;
    result << m_value;
    return result;
}
