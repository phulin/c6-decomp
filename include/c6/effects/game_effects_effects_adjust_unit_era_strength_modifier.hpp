#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEraStrengthModifier
namespace GameEffects::Effects {
class AdjustUnitEraStrengthModifier : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2432e80
    virtual ~AdjustUnitEraStrengthModifier();  // virtual slot 0
    // XP2 declaration 0x24b6cd0
    AdjustUnitEraStrengthModifier();
    // XP2 declaration 0x2357110
    static const char * GetTypeName();
    // XP2 declaration 0x2357120
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2357130
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23571b0
    virtual bool Apply(GameEffects::UnitReference object);  // virtual slot 13
    // XP2 declaration 0x23571e0
    virtual bool Remove(GameEffects::UnitReference object);  // virtual slot 14
    // XP2 declaration 0x2357210
    virtual bool SupportsRemove() const;  // virtual slot 7
private:
    int m_Amount;  // offset 0x8
};
}
#endif // XP2 scaffold
