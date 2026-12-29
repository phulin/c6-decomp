#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }

namespace GameCore::Interfaces::YieldContributions {

using Container = ::Data::TypedVariantMap;

} // namespace GameCore::Interfaces::YieldContributions

namespace GameCore::Interfaces::YieldContributions {

enum Keys { Version = -1889659488, List = 453355737, YieldChangeType = 816855556, Plots = -1310023685, ImprovementYieldContributions = 1413845500, };

} // namespace GameCore::Interfaces::YieldContributions

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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
