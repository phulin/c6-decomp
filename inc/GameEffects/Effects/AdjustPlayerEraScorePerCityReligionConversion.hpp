#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerEraScorePerCityReligionConversion final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
public:
    // XP2 declaration 0x23a61b0
    static const char * GetTypeName();
    // XP2 declaration 0x23a61c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a61d0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a6250
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a6290
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
