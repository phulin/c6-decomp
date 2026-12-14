#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityExtraAccumulateSpecificResource : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23ce8b0
    static const char * GetTypeName();
    // XP2 declaration 0x23ce8c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24375f0
    virtual ~AdjustCityExtraAccumulateSpecificResource();
    // XP2 declaration 0x25e9f80
    AdjustCityExtraAccumulateSpecificResource();
private:
    GameCore::ResourceTypes m_ResourceType;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
