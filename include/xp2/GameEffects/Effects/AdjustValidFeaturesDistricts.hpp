#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustValidFeaturesDistricts : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x235c260
    static const char * GetTypeName();
    // XP2 declaration 0x235c270
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433840
    virtual ~AdjustValidFeaturesDistricts();
    // XP2 declaration 0x24cc0e0
    AdjustValidFeaturesDistricts();
private:
    GameCore::DistrictTypes m_District;  // 0x8
    GameCore::FeatureTypes m_Feature;  // 0xc
};

} // namespace xp2::GameEffects::Effects
