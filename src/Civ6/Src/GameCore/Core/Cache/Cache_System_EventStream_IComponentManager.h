#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::System::EventStream {

struct EntryStatus {
    uint m_hType;
    uint m_uiAllocated;
    uint m_uiReserved;
    uint m_uiMaxAllocated;
    uint m_uiMaxReserved;
    uint m_uiNodeSize;
    // XP2 declaration 0x2706dc0
    EntryStatus();
};

} // namespace GameCore::Cache::System::EventStream

namespace GameCore::Cache::System::EventStream { struct EntryStatus; }

namespace GameCore::Cache::System::EventStream {

using EntryStatusList = eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>;

} // namespace GameCore::Cache::System::EventStream

namespace GameCore::Interfaces { class ILogFile1; }

namespace GameCore::Cache::System::EventStream {

class IComponentManager {
public:
    // XP2 declaration 0x27f8e50
    virtual const char * GetName() const;
    // XP2 declaration 0x27f9000
    virtual GameCore::Interfaces::ILogFile1 * GetLogFile() const;
    // XP2 declaration 0x27f8e60
    virtual void LogStatus() const;
    // XP2 declaration 0x27f9010
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x27f9020
    virtual void CachingEventPlaybackComplete() const;
};

inline EntryStatus::EntryStatus()
    : m_hType(0), m_uiAllocated(0), m_uiReserved(0), m_uiMaxAllocated(0), m_uiMaxReserved(0), m_uiNodeSize(0) {}
}
