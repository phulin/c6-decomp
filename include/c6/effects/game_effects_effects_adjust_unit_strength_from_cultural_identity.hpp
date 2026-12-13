#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity
namespace GameEffects::Effects {
class AdjustUnitStrengthFromCulturalIdentity : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x25968e0
    AdjustUnitStrengthFromCulturalIdentity();
    // No separate body
    AdjustUnitStrengthFromCulturalIdentity(const GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity &);
    // No separate body
    AdjustUnitStrengthFromCulturalIdentity(GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity &&);
    // No separate body
    GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity & operator=(const GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity &);
    // No separate body
    GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity & operator=(GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity &&);
    // XP2 declaration 0x2436610
    // XP2 declaration 0x2436640
    virtual ~AdjustUnitStrengthFromCulturalIdentity();  // virtual slot 0
    // XP2 declaration 0x23a98f0
    static const char * GetTypeName();
    // XP2 declaration 0x23a9900
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a9910
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23a9a60
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);  // virtual slot 5
    // XP2 declaration 0x23a9b80
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);  // virtual slot 6
    // XP2 declaration 0x23a9ca0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
private:
    GameEffects::Instance * m_pGameEffects;  // offset 0x8
    GameEffects::ModifierId m_ModifierId;  // offset 0x10
    GameEffects::ModifierObjectReference m_Owner;  // offset 0x28
    int m_iMaxAmount;  // offset 0x38
    int m_iThresholdPercent;  // offset 0x3c
    int m_iCalculatedAmount;  // offset 0x40
};
}
#endif // XP2 scaffold
