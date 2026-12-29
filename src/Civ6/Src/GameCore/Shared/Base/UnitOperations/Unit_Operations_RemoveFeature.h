#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct Request; }
namespace GameCore::Unit::Operations { struct StartData; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations {

class RemoveFeature : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2da8ad0
    static void Register();
    // XP2 declaration 0x2da8b00
    static GameCore::Unit::Operations::RemoveFeature * Create();
    // XP2 declaration 0x2da9720
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2da8b40
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2da8b70
    RemoveFeature();
    // XP2 declaration 0x2da8ba0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2da8c30
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2da9030
    static GameCore::Unit::Operations::Request MakeRequest();
protected:
    // XP2 declaration 0x2da9050
    virtual int ObtainYield(GameCore::Player::Instance * pkPlayer, GameCore::FeatureTypes eFeature, GameCore::Unit::Instance * pkUnit) const;
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da9720
inline Types::TypeHash RemoveFeature::GetOperationHash() {
    return Types::TypeHash::REMOVE_FEATURE;
}

} // namespace GameCore::Unit::Operations
