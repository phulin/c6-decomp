#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaHammurabiDistricts
namespace GameEffects::Effects {
class DiplomacyAgendaHammurabiDistricts : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2433dd0
    virtual ~DiplomacyAgendaHammurabiDistricts();  // virtual slot 0
    // XP2 declaration 0x24d73a0
    DiplomacyAgendaHammurabiDistricts();
    // XP2 declaration 0x23623a0
    static const char * GetTypeName();
    // XP2 declaration 0x23623b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2362530
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x23627c0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
    // XP2 declaration 0x23627d0
    virtual bool SupportsRemove() const;  // virtual slot 7
    // XP2 declaration 0x23627e0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2362830
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x23623c0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    int m_bonusForFullCity;  // offset 0x78
    int m_penaltyForEmptyCity;  // offset 0x7c
    int m_bonusForGoodSpread;  // offset 0x80
    int m_penaltyForBadSpread;  // offset 0x84
};
}
#endif // XP2 scaffold
