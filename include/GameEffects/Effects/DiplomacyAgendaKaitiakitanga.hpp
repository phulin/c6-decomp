#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Diplomacy.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2438960
class DiplomacyAgendaKaitiakitanga : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23dacc0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x23dae50
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
protected:
    // XP2 declaration 0x2438980
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x261a720
    DiplomacyAgendaKaitiakitanga();
private:
    float m_TopPercentage;  // 0x78
    float m_BottomPercentage;  // 0x7c
    int m_TopRankingDiploMod;  // 0x80
    int m_BottomRankingDiploMod;  // 0x84
};

} // namespace GameEffects::Effects
