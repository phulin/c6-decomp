#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Operation; }

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RemoveImprovement.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations::XP2 {

class RemoveImprovement : public GameCore::Unit::Operations::RemoveImprovement {
public:
    // XP2 declaration 0x2dc78e0
    static void Register();
    // XP2 declaration 0x2dc7910
    static GameCore::Unit::Operations::XP2::RemoveImprovement * Create();
    // XP2 declaration 0x2dc7b30
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dc7980
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dc79b0
    RemoveImprovement();
    // XP2 declaration 0x2dc79e0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
};

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc7b30
inline Types::TypeHash RemoveImprovement::GetOperationHash() {
    return Types::TypeHash::REMOVE_IMPROVEMENT;
}

} // namespace GameCore::Unit::Operations::XP2
