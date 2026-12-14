#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaTurtler : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23dbff0
    static const char * GetTypeName();
    // XP2 declaration 0x23dc000
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23dc010
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x23dc0e0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23dc160
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2438a20
    virtual ~DiplomacyAgendaTurtler();
protected:
    // XP2 declaration 0x2438a40
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x261be50
    DiplomacyAgendaTurtler();
private:
    int m_TopRankingDiploMod;  // 0x78
    int m_BottomRankingDiploMod;  // 0x7c
};

} // namespace xp2::GameEffects::Effects
