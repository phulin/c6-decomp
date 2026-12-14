#pragma once

#include "xp2/types.hpp"

namespace GameCore::Interfaces {

class IEngineUtility1 {
public:
    virtual bool HasGameCoreLock() = 0;
    virtual void ReleaseGameCoreLock() = 0;
    virtual void GetGameCoreLock() = 0;
    // XP2 declaration 0x290bbc0
    static ::Types::GUID GetInterfaceId();
};
} // namespace GameCore::Interfaces
