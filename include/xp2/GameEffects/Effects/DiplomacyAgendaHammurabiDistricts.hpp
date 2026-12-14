#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaHammurabiDistricts : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23623a0
    static const char * GetTypeName();
    // XP2 declaration 0x23623b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23623c0
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x2362530
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23627c0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23627d0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x23627e0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2362830
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x2433dd0
    virtual ~DiplomacyAgendaHammurabiDistricts();
    // XP2 declaration 0x24d73a0
    DiplomacyAgendaHammurabiDistricts();
private:
    int m_bonusForFullCity;  // 0x78
    int m_penaltyForEmptyCity;  // 0x7c
    int m_bonusForGoodSpread;  // 0x80
    int m_penaltyForBadSpread;  // 0x84
};

} // namespace xp2::GameEffects::Effects
