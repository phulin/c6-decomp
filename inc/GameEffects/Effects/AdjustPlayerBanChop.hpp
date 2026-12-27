#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/FeatureTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerBanChop final : public GameEffects::Effects::PlayerEffect {
    GameCore::FeatureTypes m_eFeature;
public:
    // XP2 declaration 0x23d2720
    static const char * GetTypeName();
    // XP2 declaration 0x23d2730
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d2740
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d27b0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d27d0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d27f0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
