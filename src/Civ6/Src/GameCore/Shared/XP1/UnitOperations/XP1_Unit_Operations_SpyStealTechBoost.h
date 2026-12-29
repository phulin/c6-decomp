#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Operation; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyStealTechBoost.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations::XP1 {

class SpyStealTechBoost : public GameCore::Unit::Operations::SpyStealTechBoost {
public:
    // XP2 declaration 0x2dc10f0
    static void Register();
    // XP2 declaration 0x2dc1120
    static GameCore::Unit::Operations::XP1::SpyStealTechBoost * Create();
    // XP2 declaration 0x2dc15b0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dc1190
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dc11c0
    SpyStealTechBoost();
    // XP2 declaration 0x2dc11f0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
protected:
    // XP2 declaration 0x2dc1580
    virtual GameCore::TechTypes _FindBestBoostToSteal(GameCore::PlayerTypes eSpyingPlayer, GameCore::PlayerTypes eTargetedPlayer) const;
};

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc15b0
inline Types::TypeHash SpyStealTechBoost::GetOperationHash() {
    return Types::TypeHash::SPY_STEAL_TECH_BOOST;
}

} // namespace GameCore::Unit::Operations::XP1
