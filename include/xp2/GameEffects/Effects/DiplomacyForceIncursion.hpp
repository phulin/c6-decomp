#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyForceIncursion : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2366eb0
    static const char * GetTypeName();
    // XP2 declaration 0x2366ec0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2367050
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2434100
    virtual ~DiplomacyForceIncursion();
protected:
    // XP2 declaration 0x2434120
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
};

} // namespace xp2::GameEffects::Effects
