#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerEraScorePerArtifactExtracted final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
public:
    // XP2 declaration 0x23a6080
    static const char * GetTypeName();
    // XP2 declaration 0x23a6090
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a60a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a6120
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a6160
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
