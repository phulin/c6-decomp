#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaZealot
namespace GameEffects::Effects {
class DiplomacyAgendaZealot : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2433ff0
    virtual ~DiplomacyAgendaZealot();  // virtual slot 0
    // XP2 declaration 0x24db9d0
    DiplomacyAgendaZealot();
    // XP2 declaration 0x2365a30
    static const char * GetTypeName();
    // XP2 declaration 0x2365a40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2365b20
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x2365bd0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
protected:
    // XP2 declaration 0x2434010
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x2365a50
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    int m_TopRankingDiploMod;  // offset 0x78
    int m_BottomRankingDiploMod;  // offset 0x7c
};
}
#endif // XP2 scaffold
