#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitDamage
namespace GameEffects::Effects {
class AdjustUnitDamage : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2432d90
    virtual ~AdjustUnitDamage();  // virtual slot 0
    // XP2 declaration 0x24b4c70
    AdjustUnitDamage();
    // XP2 declaration 0x23569a0
    static const char * GetTypeName();
    // XP2 declaration 0x23569b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23569c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x2356a40
    virtual bool Apply(GameEffects::UnitReference object);  // virtual slot 13
    // XP2 declaration 0x2356a70
    virtual bool Remove(GameEffects::UnitReference object);  // virtual slot 14
private:
    int m_iDamageAmount;  // offset 0x8
};
}
#endif // XP2 scaffold
