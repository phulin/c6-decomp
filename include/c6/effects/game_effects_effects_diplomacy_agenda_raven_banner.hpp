#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaRavenBanner
namespace GameEffects::Effects {
class DiplomacyAgendaRavenBanner : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x24389f0
    virtual ~DiplomacyAgendaRavenBanner();  // virtual slot 0
    // XP2 declaration 0x261b890
    DiplomacyAgendaRavenBanner();
    // XP2 declaration 0x23dbc70
    static const char * GetTypeName();
    // XP2 declaration 0x23dbc80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23dbe20
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x23dbfe0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
protected:
    // XP2 declaration 0x2438a10
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x23dbc90
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    float m_TopPercentage;  // offset 0x78
    float m_BottomPercentage;  // offset 0x7c
    int m_TopRankingDiploMod;  // offset 0x80
    int m_BottomRankingDiploMod;  // offset 0x84
};
}
#endif // XP2 scaffold
