#pragma once

#include "Libraries.hpp"

namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/BaseEffect.hpp"
#include "GameEffects/ModifierObjectReference.hpp"

namespace GameEffects::Effects {

class AddMountainPortal final : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x23cc990
    static const char * GetTypeName();
    // XP2 declaration 0x23cc9a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cc9b0
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23ccac0
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
};

} // namespace GameEffects::Effects
