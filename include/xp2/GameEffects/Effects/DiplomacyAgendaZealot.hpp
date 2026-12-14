#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaZealot : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2365a30
    static const char * GetTypeName();
    // XP2 declaration 0x2365a40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2365a50
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x2365b20
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2365bd0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2433ff0
    virtual ~DiplomacyAgendaZealot();
protected:
    // XP2 declaration 0x2434010
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x24db9d0
    DiplomacyAgendaZealot();
private:
    int m_TopRankingDiploMod;  // 0x78
    int m_BottomRankingDiploMod;  // 0x7c
};

} // namespace xp2::GameEffects::Effects
