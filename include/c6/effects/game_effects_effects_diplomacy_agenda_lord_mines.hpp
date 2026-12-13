#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaLordMines
namespace GameEffects::Effects {
class DiplomacyAgendaLordMines : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2433e40
    virtual ~DiplomacyAgendaLordMines();  // virtual slot 0
    // XP2 declaration 0x24d8510
    DiplomacyAgendaLordMines();
    // XP2 declaration 0x23632e0
    static const char * GetTypeName();
    // XP2 declaration 0x23632f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2363490
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x2363650
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
protected:
    // XP2 declaration 0x2433e60
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x2363300
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    float m_TopPercentage;  // offset 0x78
    float m_BottomPercentage;  // offset 0x7c
    int m_TopRankingDiploMod;  // offset 0x80
    int m_BottomRankingDiploMod;  // offset 0x84
};
}
#endif // XP2 scaffold
