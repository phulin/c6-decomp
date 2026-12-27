#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerEraScorePerSpySuccessfulMission final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
public:
    // XP2 declaration 0x23a7120
    static const char * GetTypeName();
    // XP2 declaration 0x23a7130
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a7140
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a71c0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a7200
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
