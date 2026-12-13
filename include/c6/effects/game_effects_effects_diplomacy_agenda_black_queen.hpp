#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaBlackQueen
namespace GameEffects::Effects {
class DiplomacyAgendaBlackQueen : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2433ce0
    virtual ~DiplomacyAgendaBlackQueen();  // virtual slot 0
    // XP2 declaration 0x24d5690
    DiplomacyAgendaBlackQueen();
    // XP2 declaration 0x2360bb0
    static const char * GetTypeName();
    // XP2 declaration 0x2360bc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2360d00
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x2360fc0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
    // XP2 declaration 0x2360fd0
    virtual bool SupportsRemove() const;  // virtual slot 7
    // XP2 declaration 0x2360fe0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2433d00
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x2360bd0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    // XP2 declaration 0x2360ed0
    int GetEspionageStrength(GameCore::PlayerTypes ePlayer);
    float m_TopEspionagePercentage;  // offset 0x78
    uint m_TopEspionageBonus;  // offset 0x7c
    int m_SpyStrengthMultiplier;  // offset 0x80
};
}
#endif // XP2 scaffold
