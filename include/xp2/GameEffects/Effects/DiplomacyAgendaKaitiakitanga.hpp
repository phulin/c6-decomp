#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaKaitiakitanga : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23daca0
    static const char * GetTypeName();
    // XP2 declaration 0x23dacb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23dacc0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x23dae50
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23db3c0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2438960
    virtual ~DiplomacyAgendaKaitiakitanga();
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

} // namespace xp2::GameEffects::Effects
