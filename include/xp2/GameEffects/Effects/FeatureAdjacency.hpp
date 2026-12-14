#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class FeatureAdjacency : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23ad6f0
    static const char * GetTypeName();
    // XP2 declaration 0x23ad700
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436c30
    // XP2 declaration 0x2436c60
    virtual ~FeatureAdjacency();
    // XP2 declaration 0x259eed0
    FeatureAdjacency();
private:
    GameCore::DistrictTypes m_District;  // 0x8
    GameCore::FeatureTypes m_Feature;  // 0xc
    GameCore::YieldTypes m_Yield;  // 0x10
    int m_TilesRequired;  // 0x14
    int m_Amount;  // 0x18
    GameCore::LocalizationString m_Description;  // 0x20
};

} // namespace xp2::GameEffects::Effects
