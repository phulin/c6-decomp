#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaHorseLord : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23da8c0
    static const char * GetTypeName();
    // XP2 declaration 0x23da8d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23da8e0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x23daaf0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23dac90
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2438930
    virtual ~DiplomacyAgendaHorseLord();
protected:
    // XP2 declaration 0x2438950
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x261a150
    DiplomacyAgendaHorseLord();
private:
    GameCore::UnitPromotionClassTypes m_eFirstClass;  // 0x78
    GameCore::UnitPromotionClassTypes m_eSecondClass;  // 0x7c
    float m_TopPercentage;  // 0x80
    float m_BottomPercentage;  // 0x84
    int m_TopRankingDiploMod;  // 0x88
    int m_BottomRankingDiploMod;  // 0x8c
};

} // namespace xp2::GameEffects::Effects
