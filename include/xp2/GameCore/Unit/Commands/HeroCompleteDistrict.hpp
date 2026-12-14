#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Commands/HeroBaseHandler.hpp"

namespace xp2::GameCore::Unit::Commands {

class HeroCompleteDistrict : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    // XP2 declaration 0x2d84650
    static void Register();
    // XP2 declaration 0x2d846d0
    static GameCore::Unit::Commands::HeroCompleteDistrict * Create();
    // XP2 declaration 0x2d84740
    HeroCompleteDistrict();
    // XP2 declaration 0x2d84790
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d84980
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d84af0
    static GameCore::Unit::Commands::Request MakeRequest();
    // XP2 declaration 0x2d84b40
    virtual ~HeroCompleteDistrict();
};

} // namespace xp2::GameCore::Unit::Commands
