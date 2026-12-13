#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaQueenNile
namespace GameEffects::Effects {
class DiplomacyAgendaQueenNile : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2433f80
    virtual ~DiplomacyAgendaQueenNile();  // virtual slot 0
    // XP2 declaration 0x24da7d0
    DiplomacyAgendaQueenNile();
    // XP2 declaration 0x2364970
    static const char * GetTypeName();
    // XP2 declaration 0x2364980
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2364b20
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x2364d10
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
    // XP2 declaration 0x2364d20
    virtual bool SupportsRemove() const;  // virtual slot 7
    // XP2 declaration 0x2364d30
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2433fa0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x2364990
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    float m_TopMilitaryPercentage;  // offset 0x78
    float m_EquivalentMilitaryPercentage;  // offset 0x7c
    uint m_TopMilitaryBonus;  // offset 0x80
    uint m_BetterMilitaryBonus;  // offset 0x84
};
}
#endif // XP2 scaffold
