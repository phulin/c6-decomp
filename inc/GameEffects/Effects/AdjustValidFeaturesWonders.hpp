#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/FeatureTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustValidFeaturesWonders final : public GameEffects::Effects::CityEffect {
    GameCore::FeatureTypes m_Feature;
public:
    // XP2 declaration 0x235c370
    static const char * GetTypeName();
    // XP2 declaration 0x235c380
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235c390
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235c400
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x235c420
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
