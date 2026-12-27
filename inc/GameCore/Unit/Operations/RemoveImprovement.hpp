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

class RemoveImprovement : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2da9d20
    static void Register();
    // XP2 declaration 0x2da9d50
    static GameCore::Unit::Operations::RemoveImprovement * Create();
    // XP2 declaration 0x2daa090
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2da9d90
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2da9dc0
    RemoveImprovement();
    // XP2 declaration 0x2da9df0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2da9f50
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2daa070
    static GameCore::Unit::Operations::Request MakeRequest();
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2daa090
inline Types::TypeHash RemoveImprovement::GetOperationHash() {
    return Types::TypeHash::REMOVE_IMPROVEMENT;
}

} // namespace GameCore::Unit::Operations
