#pragma once

#include "Libraries.hpp"

namespace GameEffects { class TypeInfo; }

#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/Effects/DiplomacySimpleEffect.hpp"
#include "GameEffects/LocalizedString.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class DiplomacyForceIncursion final : public GameEffects::Effects::DiplomacySimpleEffect {
public:
    // XP2 declaration 0x2366eb0
    static const char * GetTypeName();
    // XP2 declaration 0x2366ec0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2366ed0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2367030
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2367040
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2367050
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2434120
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
};

} // namespace GameEffects::Effects
