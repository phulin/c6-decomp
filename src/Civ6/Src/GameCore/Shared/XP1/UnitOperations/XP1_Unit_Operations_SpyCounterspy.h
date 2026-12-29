#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Operation; }

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyCounterspy.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations::XP1 {

class SpyCounterspy : public GameCore::Unit::Operations::SpyCounterspy {
public:
    // XP2 declaration 0x2dba570
    static void Register();
    // XP2 declaration 0x2dba5a0
    static GameCore::Unit::Operations::XP1::SpyCounterspy * Create();
    // XP2 declaration 0x2dbaa20
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dba610
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dba640
    SpyCounterspy();
    // XP2 declaration 0x2dba670
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
};

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbaa20
inline Types::TypeHash SpyCounterspy::GetOperationHash() {
    return Types::TypeHash::SPY_COUNTERSPY;
}

} // namespace GameCore::Unit::Operations::XP1
