#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/ResourceUsageType.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustCO2GenerationReduction final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
    GameCore::ResourceUsageType m_ResourceUsageType;
public:
    // XP2 declaration 0x23ce2f0
    static const char * GetTypeName();
    // XP2 declaration 0x23ce300
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ce310
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23ce400
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23ce420
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
