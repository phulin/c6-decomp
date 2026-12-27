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

class Retrain : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2dab1f0
    static void Register();
    // XP2 declaration 0x2dab220
    static GameCore::Unit::Operations::Retrain * Create();
    // XP2 declaration 0x2dab330
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dab260
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dab290
    Retrain();
    // XP2 declaration 0x2dab2c0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2dab2d0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2dab330
inline Types::TypeHash Retrain::GetOperationHash() {
    return Types::TypeHash::RETRAIN;
}

} // namespace GameCore::Unit::Operations
