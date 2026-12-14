#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Commands/HeroBaseHandler.hpp"

namespace xp2::GameCore::Unit::Commands {

class HeroForceLevyMilitary : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    // XP2 declaration 0x2d85e90
    static void Register();
    // XP2 declaration 0x2d85f10
    static GameCore::Unit::Commands::HeroForceLevyMilitary * Create();
    // XP2 declaration 0x2d85f80
    HeroForceLevyMilitary();
    // XP2 declaration 0x2d85fd0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
protected:
    // XP2 declaration 0x2d861b0
    bool CanLevyPlayerMilitary(GameCore::PlayerTypes eMyPlayer, GameCore::PlayerTypes eSubjectPlayer, GameCore::Unit::Commands::ResultsType * pkResults) const;
public:
    // XP2 declaration 0x2d86390
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d864f0
    static GameCore::Unit::Commands::Request MakeRequest();
    // XP2 declaration 0x2d86540
    virtual ~HeroForceLevyMilitary();
};

} // namespace xp2::GameCore::Unit::Commands
