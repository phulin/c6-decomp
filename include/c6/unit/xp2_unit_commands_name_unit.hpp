#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::XP2::NameUnit
namespace GameCore::Unit::Commands::XP2 {
class NameUnit : public GameCore::Unit::Commands::NameUnit {
public:
    // XP2 declaration 0x2d93990
    virtual ~NameUnit();  // virtual slot 0
    // XP2 declaration 0x2d93770
    static void Register();
    // XP2 declaration 0x2d937f0
    static GameCore::Unit::Commands::XP2::NameUnit * Create();
    // XP2 declaration 0x2d93860
    NameUnit();
    // XP2 declaration 0x2d93880
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);  // virtual slot 3
};
}
#endif // XP2 scaffold
