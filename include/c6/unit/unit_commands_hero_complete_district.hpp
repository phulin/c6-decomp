#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::HeroCompleteDistrict
namespace GameCore::Unit::Commands {
class HeroCompleteDistrict : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    // XP2 declaration 0x2d84b40
    virtual ~HeroCompleteDistrict();  // virtual slot 0
    // XP2 declaration 0x2d84650
    static void Register();
    // XP2 declaration 0x2d846d0
    static GameCore::Unit::Commands::HeroCompleteDistrict * Create();
    // XP2 declaration 0x2d84740
    HeroCompleteDistrict();
    // XP2 declaration 0x2d84790
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);  // virtual slot 3
    // XP2 declaration 0x2d84980
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);  // virtual slot 5
    // XP2 declaration 0x2d84af0
    static GameCore::Unit::Commands::Request MakeRequest();
};
}
#endif // XP2 scaffold
