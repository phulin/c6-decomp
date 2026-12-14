#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DiplomacySimpleEffect.hpp"

namespace xp2::GameEffects::Effects {

class DiplomacyGovernments : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23670a0
    static const char * GetTypeName();
    // XP2 declaration 0x23670b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2367300
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2434130
    virtual ~DiplomacyGovernments();
};

} // namespace xp2::GameEffects::Effects
