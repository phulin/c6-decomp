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

class PlantForest : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2da6220
    static void Register();
    // XP2 declaration 0x2da6250
    static GameCore::Unit::Operations::PlantForest * Create();
    // XP2 declaration 0x2da6670
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2da6290
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2da62c0
    PlantForest();
    // XP2 declaration 0x2da62f0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2da6420
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2da6650
    static GameCore::Unit::Operations::Request MakeRequest();
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da6670
inline Types::TypeHash PlantForest::GetOperationHash() {
    return Types::TypeHash::PLANT_FOREST;
}

} // namespace GameCore::Unit::Operations
