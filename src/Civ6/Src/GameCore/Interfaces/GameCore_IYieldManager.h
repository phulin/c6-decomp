#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }

namespace GameCore::Interfaces::YieldContributions {

using Container = ::Data::TypedVariantMap;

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

inline ::Types::GUID IYieldManager1::GetInterfaceId() {
    static const ::Types::GUID id = {0xfbdad473, 0xe342, 0x4218,
            {0xb4, 0xb7, 0x9e, 0xe4, 0x24, 0x7f, 0x8a, 0x5d}};
    return id;
}
}
