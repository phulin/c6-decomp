#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAccumulatingBonus
namespace GameEffects::Effects {
class AdjustAccumulatingBonus : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x24357f0
    virtual ~AdjustAccumulatingBonus();  // virtual slot 0
    // XP2 declaration 0x25736b0
    AdjustAccumulatingBonus();
    // XP2 declaration 0x23a1510
    static const char * GetTypeName();
    // XP2 declaration 0x23a1520
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a1530
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23a1670
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x23a1680
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
private:
    int m_iIncrement;  // offset 0x8
    int m_iInterval;  // offset 0xc
    GameCore::GovernmentBonusTypes m_eBonus;  // offset 0x10
};
}
#endif // XP2 scaffold
