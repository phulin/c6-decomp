#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaFlatEarther
namespace GameEffects::Effects {
class DiplomacyAgendaFlatEarther : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2438900
    virtual ~DiplomacyAgendaFlatEarther();  // virtual slot 0
    // XP2 declaration 0x2619b80
    DiplomacyAgendaFlatEarther();
    // XP2 declaration 0x23da5c0
    static const char * GetTypeName();
    // XP2 declaration 0x23da5d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23da750
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x23da8b0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
protected:
    // XP2 declaration 0x2438920
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x23da5e0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    int m_TopRankingDiploMod;  // offset 0x78
    int m_DiploModForCircumnavigation;  // offset 0x7c
    int m_DiploModPerSpaceport;  // offset 0x80
    int m_DiploModPerSpaceProject;  // offset 0x84
};
}
#endif // XP2 scaffold
