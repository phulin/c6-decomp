#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerEraScorePerNaturalWonderDiscovered final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
public:
    // XP2 declaration 0x23a6d90
    static const char * GetTypeName();
    // XP2 declaration 0x23a6da0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a6db0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a6e30
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a6e70
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
