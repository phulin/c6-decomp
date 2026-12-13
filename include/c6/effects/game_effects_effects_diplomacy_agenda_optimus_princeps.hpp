#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaOptimusPrinceps
namespace GameEffects::Effects {
class DiplomacyAgendaOptimusPrinceps : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2433ef0
    virtual ~DiplomacyAgendaOptimusPrinceps();  // virtual slot 0
    // XP2 declaration 0x24d9670
    DiplomacyAgendaOptimusPrinceps();
    // XP2 declaration 0x2363ce0
    static const char * GetTypeName();
    // XP2 declaration 0x2363cf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2363e90
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x2364070
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
    // XP2 declaration 0x2364080
    virtual bool SupportsRemove() const;  // virtual slot 7
    // XP2 declaration 0x2364090
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2433f10
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x2363d00
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    float m_TopTerritoryPercentage;  // offset 0x78
    float m_EquivalentTerritoryPercentage;  // offset 0x7c
    uint m_TopTerritoryBonus;  // offset 0x80
    uint m_BetterTerritoryBonus;  // offset 0x84
};
}
#endif // XP2 scaffold
