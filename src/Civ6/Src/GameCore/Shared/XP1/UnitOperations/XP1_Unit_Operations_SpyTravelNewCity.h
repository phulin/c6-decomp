#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Operation; }

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyTravelNewCity.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations::XP1 {

class SpyTravelNewCity : public GameCore::Unit::Operations::SpyTravelNewCity {
public:
    // XP2 declaration 0x2dc15e0
    static void Register();
    // XP2 declaration 0x2dc1610
    static GameCore::Unit::Operations::XP1::SpyTravelNewCity * Create();
    // XP2 declaration 0x2dc1be0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dc1680
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dc16b0
    SpyTravelNewCity();
    // XP2 declaration 0x2dc16e0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
protected:
    // XP2 declaration 0x2dc1a00
    virtual bool IsValidTeleportDestination(const GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord kDestination) const;
};

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc1be0
inline Types::TypeHash SpyTravelNewCity::GetOperationHash() {
    return Types::TypeHash::SPY_TRAVEL_NEW_CITY;
}

} // namespace GameCore::Unit::Operations::XP1
