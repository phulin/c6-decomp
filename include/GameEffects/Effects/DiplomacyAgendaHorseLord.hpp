#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Diplomacy.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2438930 0x261a150
class DiplomacyAgendaHorseLord : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
protected:
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    GameCore::UnitPromotionClassTypes m_eFirstClass;  // 0x78
    GameCore::UnitPromotionClassTypes m_eSecondClass;  // 0x7c
    float m_TopPercentage;  // 0x80
    float m_BottomPercentage;  // 0x84
    int m_TopRankingDiploMod;  // 0x88
    int m_BottomRankingDiploMod;  // 0x8c
};

} // namespace GameEffects::Effects
