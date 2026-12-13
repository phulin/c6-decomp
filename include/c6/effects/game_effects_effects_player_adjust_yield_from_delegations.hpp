#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerAdjustYieldFromDelegations
namespace GameEffects::Effects {
class PlayerAdjustYieldFromDelegations : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2434c40
    virtual ~PlayerAdjustYieldFromDelegations();  // virtual slot 0
    // XP2 declaration 0x24f7690
    PlayerAdjustYieldFromDelegations();
    // XP2 declaration 0x2370340
    static const char * GetTypeName();
    // XP2 declaration 0x2370350
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2370360
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x2370420
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x2370440
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
private:
    GameCore::YieldTypes m_Yield;  // offset 0x8
    int m_Amount;  // offset 0xc
};
}
#endif // XP2 scaffold
