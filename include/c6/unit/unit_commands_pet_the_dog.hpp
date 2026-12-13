#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::PetTheDog
namespace GameCore::Unit::Commands {
class PetTheDog : public GameCore::Unit::Commands::BaseHandler {
public:
    // XP2 declaration 0x2d8e340
    virtual ~PetTheDog();  // virtual slot 0
    // XP2 declaration 0x2d8de90
    static void Register();
    // XP2 declaration 0x2d8df10
    static GameCore::Unit::Commands::PetTheDog * Create();
    // XP2 declaration 0x2d8df50
    PetTheDog();
    // XP2 declaration 0x2d8df80
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);  // virtual slot 3
    // XP2 declaration 0x2d8e190
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);  // virtual slot 5
    // XP2 declaration 0x2d8e2f0
    static GameCore::Unit::Commands::Request MakeRequest();
private:
    GameCore::UnitTypes m_eValidUnit;  // offset 0x10
    bool m_bCheckedForCat;  // offset 0x14
    bool m_bCatEnabled;  // offset 0x15
};
}
#endif // XP2 scaffold
