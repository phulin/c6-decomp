#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::HeroCreateRandomResource
namespace GameCore::Unit::Commands {
class HeroCreateRandomResource : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    // XP2 declaration 0x2d853a0
    virtual ~HeroCreateRandomResource();  // virtual slot 0
    // XP2 declaration 0x2d84b60
    static void Register();
    // XP2 declaration 0x2d84be0
    static GameCore::Unit::Commands::HeroCreateRandomResource * Create();
    // XP2 declaration 0x2d84c50
    HeroCreateRandomResource();
    // XP2 declaration 0x2d84ca0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);  // virtual slot 3
    // XP2 declaration 0x2d84f80
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);  // virtual slot 5
    // XP2 declaration 0x2d85240
    static GameCore::Unit::Commands::Request MakeRequest();
    // XP2 declaration 0x2d84f00
    static bool ResourceIsValidAtTarget(const GameCore::Definition::Resource * pkResourceInfo, const GameCore::Map::Plot::Instance * pkPlot);
};
}
#endif // XP2 scaffold
