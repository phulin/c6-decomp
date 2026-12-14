#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlayerDiplomacy2 : public GameCore::Interfaces::ICvUnknown {
public:
    IPlayerDiplomacy2();
    static ::Types::GUID GetInterfaceId();

    virtual int GetMinAllianceLevel() const = 0;
    virtual int GetMaxAllianceLevel() const = 0;
    virtual float GetAverageAllianceLevel() const = 0;
};

} // namespace GameCore::Interfaces
