#pragma once

#include "Libraries.hpp"

namespace GameCore::Interfaces { class ILogFile1; }

#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"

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

} // namespace GameCore::Cache::System::EventStream
