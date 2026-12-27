#pragma once

#include "Libraries.hpp"

#include "GameCore/DistrictTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/Interfaces/YieldContributions/Container.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

namespace GameCore::Interfaces {

class IYieldManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c94b60
    static ::Types::GUID GetInterfaceId();
    virtual int GetYieldFrom(GameCore::DistrictTypes, GameCore::YieldTypes, uint) = 0;
    virtual int GetYieldFrom(GameCore::ImprovementTypes, GameCore::YieldTypes, uint) = 0;
    virtual int GetPlayerYieldFrom(GameCore::PlayerTypes, GameCore::ImprovementTypes, GameCore::YieldTypes, uint, GameCore::Interfaces::YieldContributions::Container *) = 0;
};

} // namespace GameCore::Interfaces
