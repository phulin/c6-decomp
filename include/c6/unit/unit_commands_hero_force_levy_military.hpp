#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::HeroForceLevyMilitary
namespace GameCore::Unit::Commands {
class HeroForceLevyMilitary : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    // XP2 declaration 0x2d86540
    virtual ~HeroForceLevyMilitary();  // virtual slot 0
    // XP2 declaration 0x2d85e90
    static void Register();
    // XP2 declaration 0x2d85f10
    static GameCore::Unit::Commands::HeroForceLevyMilitary * Create();
    // XP2 declaration 0x2d85f80
    HeroForceLevyMilitary();
    // XP2 declaration 0x2d85fd0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);  // virtual slot 3
    // XP2 declaration 0x2d86390
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);  // virtual slot 5
    // XP2 declaration 0x2d864f0
    static GameCore::Unit::Commands::Request MakeRequest();
protected:
    // XP2 declaration 0x2d861b0
    bool CanLevyPlayerMilitary(GameCore::PlayerTypes eMyPlayer, GameCore::PlayerTypes eSubjectPlayer, GameCore::Unit::Commands::ResultsType * pkResults) const;
};
}
#endif // XP2 scaffold
