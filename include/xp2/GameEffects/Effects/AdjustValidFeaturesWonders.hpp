#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustValidFeaturesWonders : public GameEffects::Effects::CityEffect {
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
    // XP2 declaration 0x2433860
    virtual ~AdjustValidFeaturesWonders();
    // XP2 declaration 0x24cc640
    AdjustValidFeaturesWonders();
private:
    GameCore::FeatureTypes m_Feature;  // 0x8
};

} // namespace xp2::GameEffects::Effects
