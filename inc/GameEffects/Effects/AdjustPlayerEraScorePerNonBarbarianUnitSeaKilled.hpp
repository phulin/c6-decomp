#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
public:
    // XP2 declaration 0x23a6ec0
    static const char * GetTypeName();
    // XP2 declaration 0x23a6ed0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a6ee0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a6f60
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a6fa0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
