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

class PillageRoute : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2da5e30
    static void Register();
    // XP2 declaration 0x2da5e60
    static GameCore::Unit::Operations::PillageRoute * Create();
    // XP2 declaration 0x2da61f0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2da5ea0
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2da5ed0
    PillageRoute();
    // XP2 declaration 0x2da5f00
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2da60e0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da61f0
inline Types::TypeHash PillageRoute::GetOperationHash() {
    return Types::TypeHash::PILLAGE_ROUTE;
}

} // namespace GameCore::Unit::Operations
