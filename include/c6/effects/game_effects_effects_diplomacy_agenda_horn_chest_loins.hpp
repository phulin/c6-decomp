#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaHornChestLoins
namespace GameEffects::Effects {
class DiplomacyAgendaHornChestLoins : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2436aa0
    virtual ~DiplomacyAgendaHornChestLoins();  // virtual slot 0
    // XP2 declaration 0x259c0c0
    DiplomacyAgendaHornChestLoins();
    // XP2 declaration 0x23abea0
    static const char * GetTypeName();
    // XP2 declaration 0x23abeb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ac0e0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 13
    // XP2 declaration 0x23ac320
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);  // virtual slot 14
    // XP2 declaration 0x23ac330
    virtual bool SupportsRemove() const;  // virtual slot 7
protected:
    // XP2 declaration 0x2436ac0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
private:
    // XP2 declaration 0x23abec0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 17
    float m_TopPercentage;  // offset 0x78
    float m_BottomPercentage;  // offset 0x7c
    int m_TopRankingDiploMod;  // offset 0x80
    int m_BottomRankingDiploMod;  // offset 0x84
    int m_CantBuildDiploMod;  // offset 0x88
    GameCore::CivicTypes m_eCantBuildCivic;  // offset 0x8c
};
}
#endif // XP2 scaffold
