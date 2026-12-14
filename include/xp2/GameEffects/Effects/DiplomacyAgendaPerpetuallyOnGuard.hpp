#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyAgendaPerpetuallyOnGuard : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23646e0
    static const char * GetTypeName();
    // XP2 declaration 0x23646f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2364700
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
public:
    // XP2 declaration 0x2364790
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2364900
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2364910
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2364920
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2433f50
    virtual ~DiplomacyAgendaPerpetuallyOnGuard();
protected:
    // XP2 declaration 0x2433f70
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x24da200
    DiplomacyAgendaPerpetuallyOnGuard();
private:
    float m_PenaltyPerOccupiedCity;  // 0x78
};

} // namespace xp2::GameEffects::Effects
