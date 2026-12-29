#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_DistrictProduction.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"

namespace GameCore::Unit::Commands::XP2 {

class DistrictProduction : public GameCore::Unit::Commands::DistrictProduction {
public:
    // XP2 declaration 0x2d93100
    static void Register();
    // XP2 declaration 0x2d93180
    static GameCore::Unit::Commands::XP2::DistrictProduction * Create();
    // XP2 declaration 0x2d931f0
    DistrictProduction();
    // XP2 declaration 0x2d93210
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d934a0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
private:
    // XP2 declaration 0x2d93390
    bool CanAddProduction(const GameCore::Unit::Instance * pkUnit, GameCore::DistrictTypes eDistrict, int & iPercentAdded);
};

} // namespace GameCore::Unit::Commands::XP2
