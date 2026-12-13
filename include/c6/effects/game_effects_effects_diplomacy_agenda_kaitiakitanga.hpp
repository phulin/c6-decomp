#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaKaitiakitanga
namespace GameEffects::Effects {
class DiplomacyAgendaKaitiakitanga : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2438960
    virtual ~DiplomacyAgendaKaitiakitanga();  // virtual slot 0
    // XP2 declaration 0x261a720
    DiplomacyAgendaKaitiakitanga();
    // XP2 declaration 0x23daca0
    static const char * GetTypeName();
    // XP2 declaration 0x23dacb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23dae50
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x23db3c0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
protected:
    // XP2 declaration 0x2438980
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x23dacc0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    float m_TopPercentage;  // offset 0x78
    float m_BottomPercentage;  // offset 0x7c
    int m_TopRankingDiploMod;  // offset 0x80
    int m_BottomRankingDiploMod;  // offset 0x84
};
}
#endif // XP2 scaffold
