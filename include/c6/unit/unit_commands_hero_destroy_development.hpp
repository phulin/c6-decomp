#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::HeroDestroyDevelopment
namespace GameCore::Unit::Commands {
class HeroDestroyDevelopment : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    // XP2 declaration 0x2d85e70
    virtual ~HeroDestroyDevelopment();  // virtual slot 0
    // XP2 declaration 0x2d85800
    static void Register();
    // XP2 declaration 0x2d85880
    static GameCore::Unit::Commands::HeroDestroyDevelopment * Create();
    // XP2 declaration 0x2d858f0
    HeroDestroyDevelopment();
    // XP2 declaration 0x2d85940
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);  // virtual slot 3
    // XP2 declaration 0x2d85c00
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);  // virtual slot 5
    // XP2 declaration 0x2d85e20
    static GameCore::Unit::Commands::Request MakeRequest();
};
}
#endif // XP2 scaffold
