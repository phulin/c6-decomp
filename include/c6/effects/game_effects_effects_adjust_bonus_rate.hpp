#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBonusRate
namespace GameEffects::Effects {
class AdjustBonusRate : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2435910
    virtual ~AdjustBonusRate();  // virtual slot 0
    // XP2 declaration 0x2575710
    AdjustBonusRate();
    // XP2 declaration 0x23a1ee0
    static const char * GetTypeName();
    // XP2 declaration 0x23a1ef0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a1f00
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23a1ff0
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x23a2000
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
private:
    int m_iBonusRate;  // offset 0x8
    GameCore::GovernmentBonusTypes m_eBonus;  // offset 0xc
};
}
#endif // XP2 scaffold
