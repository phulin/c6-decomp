#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit { class Instance; }

#include "GameCore/BuildingTypes.hpp"
#include "GameCore/Unit/Commands/BaseHandler.hpp"
#include "GameCore/Unit/Commands/ResultsType.hpp"
#include "GameCore/UnitCommandTypes.hpp"

namespace GameCore::Unit::Commands {

class BuildingProduction : public GameCore::Unit::Commands::BaseHandler {
public:
    // XP2 declaration 0x2d7e950
    static void Register();
    // XP2 declaration 0x2d7e9d0
    static GameCore::Unit::Commands::BuildingProduction * Create();
    // XP2 declaration 0x2d7ea30
    BuildingProduction();
    // XP2 declaration 0x2d7ea50
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d7ecb0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d7ea10
    static GameCore::UnitCommandTypes GetCommandType();
private:
    // XP2 declaration 0x2d7ebd0
    bool CanAddProduction(const GameCore::Unit::Instance * pkUnit, GameCore::BuildingTypes eBuilding, int & iPercentAdded);
};

} // namespace GameCore::Unit::Commands
