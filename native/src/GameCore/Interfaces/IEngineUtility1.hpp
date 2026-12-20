#pragma once

#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IScriptSystem1;
class ILoggingManager1;
class IAchievements1;
class IHallofFame1;

// Prefix through +0x40 of the Civ6 EngineUtility vtable at 0x53a6c90.
class IEngineUtility1 : public ICvUnknown {
public:
    virtual IScriptSystem1* GetScriptSystem() = 0;
    virtual ILoggingManager1* GetLoggingManager() = 0;
    virtual IAchievements1* GetAchievements() = 0;
    virtual IHallofFame1* GetHallofFame() = 0;
    virtual bool HasGameCoreLock() = 0;
    virtual void ReleaseGameCoreLock() = 0;
    virtual void GetGameCoreLock() = 0;
};

} // namespace GameCore::Interfaces
