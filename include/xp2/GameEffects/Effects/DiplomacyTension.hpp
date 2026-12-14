#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyTension : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23dc350
    static const char * GetTypeName();
    // XP2 declaration 0x23dc360
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23dc370
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23dc3f0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23dc400
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x23dc410
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2438a80
    virtual ~DiplomacyTension();
protected:
    // XP2 declaration 0x2438aa0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
public:
    // XP2 declaration 0x261c9e0
    DiplomacyTension();
};

} // namespace xp2::GameEffects::Effects
