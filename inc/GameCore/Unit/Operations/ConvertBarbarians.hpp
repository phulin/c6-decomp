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

class ConvertBarbarians : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2d9b280
    static void Register();
    // XP2 declaration 0x2d9b2b0
    static GameCore::Unit::Operations::ConvertBarbarians * Create();
    // XP2 declaration 0x2d9b900
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2d9b2f0
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2d9b320
    ConvertBarbarians();
    // XP2 declaration 0x2d9b350
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2d9b500
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9b900
inline Types::TypeHash ConvertBarbarians::GetOperationHash() {
    return Types::TypeHash::CONVERT_BARBARIANS;
}

} // namespace GameCore::Unit::Operations
