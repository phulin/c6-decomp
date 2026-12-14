#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaFlatEarther : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23da5c0
    static const char * GetTypeName();
    // XP2 declaration 0x23da5d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23da5e0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x23da750
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23da8b0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2438900
    virtual ~DiplomacyAgendaFlatEarther();
protected:
    // XP2 declaration 0x2438920
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x2619b80
    DiplomacyAgendaFlatEarther();
private:
    int m_TopRankingDiploMod;  // 0x78
    int m_DiploModForCircumnavigation;  // 0x7c
    int m_DiploModPerSpaceport;  // 0x80
    int m_DiploModPerSpaceProject;  // 0x84
};

} // namespace xp2::GameEffects::Effects
