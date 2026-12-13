#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaLawgiver
namespace GameEffects::Effects {
class DiplomacyAgendaLawgiver : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2438990
    virtual ~DiplomacyAgendaLawgiver();  // virtual slot 0
    // XP2 declaration 0x261acf0
    DiplomacyAgendaLawgiver();
    // XP2 declaration 0x23db3d0
    static const char * GetTypeName();
    // XP2 declaration 0x23db3e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23db5d0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x23db8e0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
protected:
    // XP2 declaration 0x24389b0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x23db3f0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    // XP2 declaration 0x23db790
    int ComputeLawgiverStatus(const GameEffects::PlayerReference & object);
    float m_TopPercentage;  // offset 0x78
    float m_BottomPercentage;  // offset 0x7c
    int m_TopRankingDiploMod;  // offset 0x80
    int m_BottomRankingDiploMod;  // offset 0x84
    int m_BonusIfNotOriginalOwner;  // offset 0x88
};
}
#endif // XP2 scaffold
