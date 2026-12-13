#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustHealCharges
namespace GameEffects::Effects {
class AdjustHealCharges : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2431e80
    virtual ~AdjustHealCharges();  // virtual slot 0
    // XP2 declaration 0x248fb60
    AdjustHealCharges();
    // XP2 declaration 0x234d540
    static const char * GetTypeName();
    // XP2 declaration 0x234d550
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234d560
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x234d5e0
    virtual bool Apply(GameEffects::UnitReference object);  // virtual slot 13
    // XP2 declaration 0x234d600
    virtual bool Remove(GameEffects::UnitReference object);  // virtual slot 14
private:
    int m_Amount;  // offset 0x8
};
}
#endif // XP2 scaffold
