#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct StartData; }

#include "GameCore/Unit/Operations/BaseHandler.hpp"
#include "GameCore/Unit/Operations/ResultsType.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "GameCore/UnitOperationTypes.hpp"

namespace GameCore::Unit::Operations {

class Sleep : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2daca80
    static void Register();
    // XP2 declaration 0x2dacab0
    static GameCore::Unit::Operations::Sleep * Create();
    // XP2 declaration 0x2daccc0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dacaf0
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dacb20
    Sleep();
    // XP2 declaration 0x2dacb50
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2dacbc0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2daccc0
inline Types::TypeHash Sleep::GetOperationHash() {
    return Types::TypeHash::SLEEP;
}

} // namespace GameCore::Unit::Operations
