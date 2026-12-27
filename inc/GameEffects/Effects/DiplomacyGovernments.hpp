#pragma once

#include "Libraries.hpp"

namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/DiplomacySimpleEffect.hpp"
#include "GameEffects/LocalizedString.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class DiplomacyGovernments final : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x23670a0
    static const char * GetTypeName();
    // XP2 declaration 0x23670b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23670c0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23672f0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2367300
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
};

} // namespace GameEffects::Effects
