#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct Request; }

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpreadReligion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations {

class RemoveHeresy : public GameCore::Unit::Operations::SpreadReligion {
public:
    // XP2 declaration 0x2da9750
    static void Register();
    // XP2 declaration 0x2da9780
    static GameCore::Unit::Operations::RemoveHeresy * Create();
    // XP2 declaration 0x2da9cd0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2da97f0
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2da9820
    RemoveHeresy();
    // XP2 declaration 0x2da9850
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2da9cb0
    static GameCore::Unit::Operations::Request MakeRequest();
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da9cd0
inline Types::TypeHash RemoveHeresy::GetOperationHash() {
    return Types::TypeHash::REMOVE_HERESY;
}

} // namespace GameCore::Unit::Operations
