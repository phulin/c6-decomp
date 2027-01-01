#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ILogging.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"

namespace GameCore::Cache::System::EventStream {

// Linux XP2 RVA 0x27f8e50
const char* IComponentManager::GetName() const {
    return "Undefined";
}

// Linux XP2 RVA 0x27f8e60
void IComponentManager::LogStatus() const {
    auto log = GetLogFile();
    if (!log || !log->IsEnabled()) return;
    EntryStatusList entries;
    GetStatus(entries);
    for (const auto& entry : entries) {
        const char* type = Dispatcher::GetEntryTypeName(entry.m_hType);
        if (type && *type)
            log->Message("%s, Type %s, Allocated %d, Max Allocated %d, Reserved %d, Node Size %d",
                         GetName(), type, entry.m_uiAllocated, entry.m_uiMaxAllocated,
                         entry.m_uiReserved, entry.m_uiNodeSize);
        else
            log->Message("%s, Type (%x08), Allocated %d, Max Allocated %d, Reserved %d, Node Size %d",
                         GetName(), entry.m_hType, entry.m_uiAllocated, entry.m_uiMaxAllocated,
                         entry.m_uiReserved, entry.m_uiNodeSize);
    }
}

// Linux XP2 RVA 0x27f9000
GameCore::Interfaces::ILogFile1 * IComponentManager::GetLogFile() const {
    return GameCore::Cache::Dispatcher::GetLogFile();
}

// Linux XP2 RVA 0x27f9010
void IComponentManager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.clear();
}

// Linux XP2 RVA 0x27f9020
void IComponentManager::CachingEventPlaybackComplete() const {
    auto* pkLog = GetLogFile();
    if (pkLog && pkLog->IsEnabled()) {
        EntryStatusList kList;
        GetStatus(kList);
        if (!kList.empty()) {
            bool bNeedsHeader = true;
            for (const auto& kEntry : kList) {
                if (kEntry.m_uiAllocated > 0) {
                    if (bNeedsHeader) {
                        pkLog->Message("ERROR: Allocated entries after caching events are complete!");
                        bNeedsHeader = false;
                    }

                    const char* pszTypeName = Dispatcher::GetEntryTypeName(kEntry.m_hType);
                    if (pszTypeName && *pszTypeName) {
                        pkLog->Message("%s, Type %s, Allocated: %d, Reserved %d", GetName(), pszTypeName, kEntry.m_uiAllocated, kEntry.m_uiReserved);
                    } else {
                        pkLog->Message("%s, Type (%x08), Allocated: %d, Reserved %d", GetName(), kEntry.m_hType, kEntry.m_uiAllocated, kEntry.m_uiReserved);
                    }
                }
            }
        }
    }
}

} // namespace GameCore::Cache::System::EventStream
