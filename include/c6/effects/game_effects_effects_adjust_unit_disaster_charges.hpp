#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitDisasterCharges
namespace GameEffects::Effects {
class AdjustUnitDisasterCharges : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x24384c0
    // XP2 declaration 0x24384f0
    virtual ~AdjustUnitDisasterCharges();  // virtual slot 0
    // XP2 declaration 0x2611300
    AdjustUnitDisasterCharges();
    // XP2 declaration 0x23d7a40
    static const char * GetTypeName();
    // XP2 declaration 0x23d7a50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d7960
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23d7a60
    virtual bool Apply(GameEffects::UnitReference object);  // virtual slot 13
    // XP2 declaration 0x23d7a90
    virtual bool Remove(GameEffects::UnitReference object);  // virtual slot 14
private:
    int m_Amount;  // offset 0x8
    GameEffects::ModifierObjectReference m_Owner;  // offset 0x10
};
}
#endif // XP2 scaffold
