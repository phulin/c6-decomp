#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::System::EventStream {

class IComponentManager {
public:
    // XP2 declaration 0x2707100
    IComponentManager();
    // XP2 declaration 0x27f8e50
    virtual const char * GetName() const;
    // XP2 declaration 0x27f8e60
    virtual void LogStatus() const;
    // XP2 declaration 0x27f9000
    virtual GameCore::Interfaces::ILogFile1 * GetLogFile() const;
    // XP2 declaration 0x27f9010
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x27f9020
    virtual void CachingEventPlaybackComplete() const;
};

} // namespace xp2::GameCore::Cache::System::EventStream
