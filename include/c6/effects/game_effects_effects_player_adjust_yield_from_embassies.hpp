#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerAdjustYieldFromEmbassies
namespace GameEffects::Effects {
class PlayerAdjustYieldFromEmbassies : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2434c60
    virtual ~PlayerAdjustYieldFromEmbassies();  // virtual slot 0
    // XP2 declaration 0x24f7bf0
    PlayerAdjustYieldFromEmbassies();
    // XP2 declaration 0x2370460
    static const char * GetTypeName();
    // XP2 declaration 0x2370470
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2370480
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x2370540
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x2370560
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
private:
    GameCore::YieldTypes m_Yield;  // offset 0x8
    int m_Amount;  // offset 0xc
};
}
#endif // XP2 scaffold
