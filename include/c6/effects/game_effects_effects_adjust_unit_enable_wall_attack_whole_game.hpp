#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame
namespace GameEffects::Effects {
class AdjustUnitEnableWallAttackWholeGame : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2438530
    virtual ~AdjustUnitEnableWallAttackWholeGame();  // virtual slot 0
    // XP2 declaration 0x2611dc0
    AdjustUnitEnableWallAttackWholeGame();
    // XP2 declaration 0x23d7bc0
    static const char * GetTypeName();
    // XP2 declaration 0x23d7bd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d7be0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23d7c40
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x23d7c70
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
private:
    bool m_Enable;  // offset 0x8
};
}
#endif // XP2 scaffold
