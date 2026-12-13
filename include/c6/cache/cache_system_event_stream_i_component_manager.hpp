#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::System::EventStream::EntryStatus
namespace GameCore::Cache::System::EventStream {
struct EntryStatus {
public:
    uint m_hType;  // offset 0x0
    uint m_uiAllocated;  // offset 0x4
    uint m_uiReserved;  // offset 0x8
    uint m_uiMaxAllocated;  // offset 0xc
    uint m_uiMaxReserved;  // offset 0x10
    uint m_uiNodeSize;  // offset 0x14
    // XP2 declaration 0x2706dc0
    EntryStatus();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::System::EventStream::IComponentManager
namespace GameCore::Cache::System::EventStream {
class IComponentManager {
public:
    // XP2 declaration 0x2707100
    IComponentManager();
    // XP2 declaration 0x27f8e50
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x27f9000
    virtual GameCore::Interfaces::ILogFile1 * GetLogFile() const;  // virtual slot 1
    // XP2 declaration 0x27f8e60
    virtual void LogStatus() const;  // virtual slot 2
    // XP2 declaration 0x27f9010
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
    // XP2 declaration 0x27f9020
    virtual void CachingEventPlaybackComplete() const;  // virtual slot 4
};
}
#endif // XP2 scaffold
