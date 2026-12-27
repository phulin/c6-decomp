#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct Request; }
namespace GameCore::Unit::Operations { struct StartData; }

#include "GameCore/Unit/Operations/BaseHandler.hpp"
#include "GameCore/Unit/Operations/ResultsType.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "GameCore/UnitOperationTypes.hpp"

namespace GameCore::Unit::Operations {

class SkipTurn : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2dac810
    static void Register();
    // XP2 declaration 0x2dac840
    static GameCore::Unit::Operations::SkipTurn * Create();
    // XP2 declaration 0x2daca50
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dac880
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dac8b0
    SkipTurn();
    // XP2 declaration 0x2dac8e0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2dac950
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2daca30
    static GameCore::Unit::Operations::Request MakeRequest();
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2daca50
inline Types::TypeHash SkipTurn::GetOperationHash() {
    return Types::TypeHash::SKIP_TURN;
}

} // namespace GameCore::Unit::Operations
