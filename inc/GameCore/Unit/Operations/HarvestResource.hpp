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

class HarvestResource : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2d9f030
    static void Register();
    // XP2 declaration 0x2d9f060
    static GameCore::Unit::Operations::HarvestResource * Create();
    // XP2 declaration 0x2d9fb60
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2d9f0a0
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2d9f0d0
    HarvestResource();
    // XP2 declaration 0x2d9f100
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2d9f190
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2d9fb40
    static GameCore::Unit::Operations::Request MakeRequest();
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9fb60
inline Types::TypeHash HarvestResource::GetOperationHash() {
    return Types::TypeHash::HARVEST_RESOURCE;
}

} // namespace GameCore::Unit::Operations
