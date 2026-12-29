#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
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

class FoundReligion : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2d9e7e0
    static void Register();
    // XP2 declaration 0x2d9e810
    static GameCore::Unit::Operations::FoundReligion * Create();
    // XP2 declaration 0x2d9eff0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2d9e850
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2d9e880
    FoundReligion();
    // XP2 declaration 0x2d9e8b0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2d9ead0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2d9efd0
    static GameCore::Unit::Operations::Request MakeRequest();
    // XP2 declaration 0x2d9eab0
    static GameCore::City::Instance * GetEligibleHolyCity(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d9ee10
    static GameCore::City::Instance * GetEligibleHolyCity(GameCore::PlayerTypes ePlayer, const GameCore::Map::Plot::Instance * pkPlot);
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9eff0
inline Types::TypeHash FoundReligion::GetOperationHash() {
    return Types::TypeHash::FOUND_RELIGION;
}

} // namespace GameCore::Unit::Operations
