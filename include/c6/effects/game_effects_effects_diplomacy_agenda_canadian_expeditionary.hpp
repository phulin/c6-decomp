#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary
namespace GameEffects::Effects {
class DiplomacyAgendaCanadianExpeditionary : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x24388d0
    virtual ~DiplomacyAgendaCanadianExpeditionary();  // virtual slot 0
    // XP2 declaration 0x26195b0
    DiplomacyAgendaCanadianExpeditionary();
    // XP2 declaration 0x23da270
    static const char * GetTypeName();
    // XP2 declaration 0x23da280
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23da420
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x23da5b0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
protected:
    // XP2 declaration 0x24388f0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x23da290
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    float m_TopPercentage;  // offset 0x78
    float m_BottomPercentage;  // offset 0x7c
    int m_TopRankingDiploMod;  // offset 0x80
    int m_BottomRankingDiploMod;  // offset 0x84
};
}
#endif // XP2 scaffold
