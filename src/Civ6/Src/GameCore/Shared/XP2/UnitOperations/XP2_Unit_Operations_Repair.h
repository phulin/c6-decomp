#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Operation; }

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Repair.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations::XP2 {

class Repair : public GameCore::Unit::Operations::Repair {
public:
    // XP2 declaration 0x2dc7b60
    static void Register();
    // XP2 declaration 0x2dc7b90
    static GameCore::Unit::Operations::XP2::Repair * Create();
    // XP2 declaration 0x2dc7ed0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dc7c00
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dc7c30
    Repair();
    // XP2 declaration 0x2dc7c60
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
};

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc7ed0
inline Types::TypeHash Repair::GetOperationHash() {
    return Types::TypeHash::REPAIR;
}

} // namespace GameCore::Unit::Operations::XP2
