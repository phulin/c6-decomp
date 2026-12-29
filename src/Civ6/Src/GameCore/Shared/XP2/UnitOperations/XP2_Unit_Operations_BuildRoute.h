#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct Request; }
namespace GameCore::Unit::Operations { struct StartData; }

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildRoute.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations::XP2 {

class BuildRoute : public GameCore::Unit::Operations::BuildRoute {
public:
    // XP2 declaration 0x2dc5350
    static void Register();
    // XP2 declaration 0x2dc5380
    static GameCore::Unit::Operations::XP2::BuildRoute * Create();
    // XP2 declaration 0x2dc5d30
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dc53f0
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dc5420
    BuildRoute();
    // XP2 declaration 0x2dc5450
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2dc58f0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2dc5c90
    static bool MakeRequest(GameCore::Unit::Operations::Request * pkRequest);
};

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc5d30
inline Types::TypeHash BuildRoute::GetOperationHash() {
    return Types::TypeHash::BUILD_ROUTE;
}

} // namespace GameCore::Unit::Operations::XP2
