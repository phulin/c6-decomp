#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"

namespace GameCore::Cache::System::EventStream {

// Linux XP2 RVA 0x27f9000
GameCore::Interfaces::ILogFile1 * IComponentManager::GetLogFile() const {
    return GameCore::Cache::Dispatcher::GetLogFile();
}

// Linux XP2 RVA 0x27f9010
void IComponentManager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.clear();
}

} // namespace GameCore::Cache::System::EventStream

namespace GameCore::Cache::System::EventStream {

// Linux XP2 RVA 0x27f9020
void IComponentManager::CachingEventPlaybackComplete() const {
    auto log = GetLogFile();
    if (!log || !log->IsEnabled()) return;
    EntryStatusList entries;
    GetStatus(entries);
    for (const auto& entry : entries) {
        if (!entry.m_uiAllocated) continue;
        log->Message("ERROR: Allocated entries after caching events are complete!");
        const char* type = Dispatcher::GetEntryTypeName(entry.m_hType);
        if (type && *type)
            log->Message("%s, Type %s, Allocated: %d, Reserved %d", GetName(), type,
                         entry.m_uiAllocated, entry.m_uiReserved);
        else
            log->Message("%s, Type (%x08), Allocated: %d, Reserved %d", GetName(), entry.m_hType,
                         entry.m_uiAllocated, entry.m_uiReserved);
    }
}

} // namespace GameCore::Cache::System::EventStream

namespace GameCore::Cache::System::EventStream {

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

} // namespace GameCore::Cache::System::EventStream

namespace GameCore::Cache::System::EventStream {

// Linux XP2 RVA 0x27f8e50
const char* IComponentManager::GetName() const {
    return "Undefined";
}

} // namespace GameCore::Cache::System::EventStream
