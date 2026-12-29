#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Operation; }

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpySabotageProduction.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations::XP1 {

class SpySabotageProduction : public GameCore::Unit::Operations::SpySabotageProduction {
public:
    // XP2 declaration 0x2dc08d0
    static void Register();
    // XP2 declaration 0x2dc0900
    static GameCore::Unit::Operations::XP1::SpySabotageProduction * Create();
    // XP2 declaration 0x2dc0cb0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dc0970
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dc09a0
    SpySabotageProduction();
    // XP2 declaration 0x2dc09d0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
};

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc0cb0
inline Types::TypeHash SpySabotageProduction::GetOperationHash() {
    return Types::TypeHash::SPY_SABOTAGE_PRODUCTION;
}

} // namespace GameCore::Unit::Operations::XP1
