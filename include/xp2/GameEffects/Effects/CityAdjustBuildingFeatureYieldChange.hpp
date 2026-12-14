#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class CityAdjustBuildingFeatureYieldChange : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x235e940
    static const char * GetTypeName();
    // XP2 declaration 0x235e950
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433b70
    virtual ~CityAdjustBuildingFeatureYieldChange();
    // XP2 declaration 0x24d1a50
    CityAdjustBuildingFeatureYieldChange();
private:
    GameCore::FeatureTypes m_eFeatureType;  // 0x8
    GameCore::YieldTypes m_eYieldType;  // 0xc
    int m_iAmount;  // 0x10
};

} // namespace xp2::GameEffects::Effects
