#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaCanadianExpeditionary : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23da270
    static const char * GetTypeName();
    // XP2 declaration 0x23da280
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23da290
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x23da420
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23da5b0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x24388d0
    virtual ~DiplomacyAgendaCanadianExpeditionary();
protected:
    // XP2 declaration 0x24388f0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x26195b0
    DiplomacyAgendaCanadianExpeditionary();
private:
    float m_TopPercentage;  // 0x78
    float m_BottomPercentage;  // 0x7c
    int m_TopRankingDiploMod;  // 0x80
    int m_BottomRankingDiploMod;  // 0x84
};

} // namespace xp2::GameEffects::Effects
