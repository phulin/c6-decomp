#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaAngevinEmpire
namespace GameEffects::Effects {
class DiplomacyAgendaAngevinEmpire : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x24388a0
    virtual ~DiplomacyAgendaAngevinEmpire();  // virtual slot 0
    // XP2 declaration 0x2618fe0
    DiplomacyAgendaAngevinEmpire();
    // XP2 declaration 0x23d9e10
    static const char * GetTypeName();
    // XP2 declaration 0x23d9e20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d9fc0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x23da260
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
protected:
    // XP2 declaration 0x24388c0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x23d9e30
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    float m_HighPopulationThreshold;  // offset 0x78
    float m_LowPopulationThreshold;  // offset 0x7c
    int m_TopRankingDiploMod;  // offset 0x80
    int m_BottomRankingDiploMod;  // offset 0x84
};
}
#endif // XP2 scaffold
