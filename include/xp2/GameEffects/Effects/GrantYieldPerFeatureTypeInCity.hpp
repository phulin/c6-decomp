#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantYieldPerFeatureTypeInCity : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x236f080
    static const char * GetTypeName();
    // XP2 declaration 0x236f090
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434a90
    virtual ~GrantYieldPerFeatureTypeInCity();
    // XP2 declaration 0x24f35c0
    GrantYieldPerFeatureTypeInCity();
private:
    GameCore::FeatureTypes m_Feature;  // 0x8
    GameCore::YieldTypes m_Yield;  // 0xc
    int m_Amount;  // 0x10
};

} // namespace xp2::GameEffects::Effects
