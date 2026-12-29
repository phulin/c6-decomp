#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Operation; }

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations::XP2 {

class Pillage : public GameCore::Unit::Operations::Pillage {
public:
    // XP2 declaration 0x2dc6cd0
    static void Register();
    // XP2 declaration 0x2dc6d00
    static GameCore::Unit::Operations::XP2::Pillage * Create();
    // XP2 declaration 0x2dc7280
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dc6d70
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dc6da0
    Pillage();
    // XP2 declaration 0x2dc6dd0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
};

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc7280
inline Types::TypeHash Pillage::GetOperationHash() {
    return Types::TypeHash::PILLAGE;
}

} // namespace GameCore::Unit::Operations::XP2
