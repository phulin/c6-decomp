#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Operation; }

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyDisruptRocketry.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations::XP1 {

class SpyDisruptRocketry : public GameCore::Unit::Operations::SpyDisruptRocketry {
public:
    // XP2 declaration 0x2dbaa50
    static void Register();
    // XP2 declaration 0x2dbaa80
    static GameCore::Unit::Operations::XP1::SpyDisruptRocketry * Create();
    // XP2 declaration 0x2dbae40
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dbaaf0
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dbab20
    SpyDisruptRocketry();
    // XP2 declaration 0x2dbab50
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
};

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbae40
inline Types::TypeHash SpyDisruptRocketry::GetOperationHash() {
    return Types::TypeHash::SPY_DISRUPT_ROCKETRY;
}

} // namespace GameCore::Unit::Operations::XP1
