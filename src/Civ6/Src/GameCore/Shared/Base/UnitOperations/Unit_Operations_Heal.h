#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct ProcessingData; }

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations {

class Heal : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2d9fba0
    static void Register();
    // XP2 declaration 0x2d9fbd0
    static GameCore::Unit::Operations::Heal * Create();
    // XP2 declaration 0x2d9ff70
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2d9fc10
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2d9fc40
    Heal();
    // XP2 declaration 0x2d9fc70
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2d9fdd0
    virtual bool Update(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2d9fe30
    virtual bool CheckComplete(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2d9fe90
    virtual bool TurnStartCheck(GameCore::Unit::Instance * pkUnit);
protected:
    // XP2 declaration 0x2d9fee0
    virtual bool CannotHealThisTerritory(const GameCore::Unit::Instance * pkUnit) const;
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9ff70
inline Types::TypeHash Heal::GetOperationHash() {
    return Types::TypeHash::HEAL;
}

} // namespace GameCore::Unit::Operations
