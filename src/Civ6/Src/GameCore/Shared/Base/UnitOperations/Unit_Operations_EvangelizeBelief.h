#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct StartData; }

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations {

class EvangelizeBelief : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2d9ccd0
    static void Register();
    // XP2 declaration 0x2d9cd00
    static GameCore::Unit::Operations::EvangelizeBelief * Create();
    // XP2 declaration 0x2d9d090
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2d9cd40
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2d9cd70
    EvangelizeBelief();
    // XP2 declaration 0x2d9cda0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2d9cf40
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9d090
inline Types::TypeHash EvangelizeBelief::GetOperationHash() {
    return Types::TypeHash::EVANGELIZE_BELIEF;
}

} // namespace GameCore::Unit::Operations
