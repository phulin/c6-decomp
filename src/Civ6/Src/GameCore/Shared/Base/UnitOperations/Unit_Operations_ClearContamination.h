#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct Request; }
namespace GameCore::Unit::Operations { struct StartData; }

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations {

class ClearContamination : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2d99bc0
    static void Register();
    // XP2 declaration 0x2d99bf0
    static GameCore::Unit::Operations::ClearContamination * Create();
    // XP2 declaration 0x2d99f20
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2d99c30
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2d99c60
    ClearContamination();
    // XP2 declaration 0x2d99c90
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2d99d20
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2d99f00
    static GameCore::Unit::Operations::Request MakeRequest();
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d99f20
inline Types::TypeHash ClearContamination::GetOperationHash() {
    return Types::TypeHash::CLEAR_CONTAMINATION;
}

} // namespace GameCore::Unit::Operations
