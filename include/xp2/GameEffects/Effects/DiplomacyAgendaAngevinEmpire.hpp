#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaAngevinEmpire : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23d9e10
    static const char * GetTypeName();
    // XP2 declaration 0x23d9e20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23d9e30
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x23d9fc0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23da260
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x24388a0
    virtual ~DiplomacyAgendaAngevinEmpire();
protected:
    // XP2 declaration 0x24388c0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x2618fe0
    DiplomacyAgendaAngevinEmpire();
private:
    float m_HighPopulationThreshold;  // 0x78
    float m_LowPopulationThreshold;  // 0x7c
    int m_TopRankingDiploMod;  // 0x80
    int m_BottomRankingDiploMod;  // 0x84
};

} // namespace xp2::GameEffects::Effects
