#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaLastVikingKing
namespace GameEffects::Effects {
class DiplomacyAgendaLastVikingKing : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2433e10
    virtual ~DiplomacyAgendaLastVikingKing();  // virtual slot 0
    // XP2 declaration 0x24d7f40
    DiplomacyAgendaLastVikingKing();
    // XP2 declaration 0x2362dd0
    static const char * GetTypeName();
    // XP2 declaration 0x2362de0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2362f80
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x23631b0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
    // XP2 declaration 0x23631c0
    virtual bool SupportsRemove() const;  // virtual slot 7
    // XP2 declaration 0x23631d0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2433e30
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x2362df0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    float m_TopMilitaryPercentage;  // offset 0x78
    float m_EquivalentMilitaryPercentage;  // offset 0x7c
    uint m_TopMilitaryBonus;  // offset 0x80
    uint m_BetterMilitaryBonus;  // offset 0x84
};
}
#endif // XP2 scaffold
