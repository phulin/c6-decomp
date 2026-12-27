#pragma once

#include "Libraries.hpp"

#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "Types/GUID.hpp"

namespace GameCore::Interfaces {

class IPlayerDiplomacy2 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8f1a0
    static ::Types::GUID GetInterfaceId();
    virtual int GetMinAllianceLevel() const = 0;
    virtual int GetMaxAllianceLevel() const = 0;
    virtual float GetAverageAllianceLevel() const = 0;
};

} // namespace GameCore::Interfaces
