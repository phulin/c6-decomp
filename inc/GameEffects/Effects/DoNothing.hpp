#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/BaseEffect.hpp"
#include "GameEffects/ModifierObjectReference.hpp"

namespace GameEffects::Effects {

class DoNothing final : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x2327d70
    static const char * GetTypeName();
    // XP2 declaration 0x2327d80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2327d90
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2327da0
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x2327db0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
