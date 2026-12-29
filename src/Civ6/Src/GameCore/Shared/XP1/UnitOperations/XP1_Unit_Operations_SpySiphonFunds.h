#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Operation; }

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpySiphonFunds.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations::XP1 {

class SpySiphonFunds : public GameCore::Unit::Operations::SpySiphonFunds {
public:
    // XP2 declaration 0x2dc0ce0
    static void Register();
    // XP2 declaration 0x2dc0d10
    static GameCore::Unit::Operations::XP1::SpySiphonFunds * Create();
    // XP2 declaration 0x2dc10c0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dc0d80
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dc0db0
    SpySiphonFunds();
    // XP2 declaration 0x2dc0de0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
};

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc10c0
inline Types::TypeHash SpySiphonFunds::GetOperationHash() {
    return Types::TypeHash::SPY_SIPHON_FUNDS;
}

} // namespace GameCore::Unit::Operations::XP1
