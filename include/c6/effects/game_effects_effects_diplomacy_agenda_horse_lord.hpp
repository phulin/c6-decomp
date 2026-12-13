#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaHorseLord
namespace GameEffects::Effects {
class DiplomacyAgendaHorseLord : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2438930
    virtual ~DiplomacyAgendaHorseLord();  // virtual slot 0
    // XP2 declaration 0x261a150
    DiplomacyAgendaHorseLord();
    // XP2 declaration 0x23da8c0
    static const char * GetTypeName();
    // XP2 declaration 0x23da8d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23daaf0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x23dac90
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
protected:
    // XP2 declaration 0x2438950
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x23da8e0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    GameCore::UnitPromotionClassTypes m_eFirstClass;  // offset 0x78
    GameCore::UnitPromotionClassTypes m_eSecondClass;  // offset 0x7c
    float m_TopPercentage;  // offset 0x80
    float m_BottomPercentage;  // offset 0x84
    int m_TopRankingDiploMod;  // offset 0x88
    int m_BottomRankingDiploMod;  // offset 0x8c
};
}
#endif // XP2 scaffold
