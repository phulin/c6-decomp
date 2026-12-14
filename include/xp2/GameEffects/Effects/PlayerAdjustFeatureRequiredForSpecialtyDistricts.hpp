#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class PlayerAdjustFeatureRequiredForSpecialtyDistricts : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x236fe90
    static const char * GetTypeName();
    // XP2 declaration 0x236fea0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434ba0
    virtual ~PlayerAdjustFeatureRequiredForSpecialtyDistricts();
    // XP2 declaration 0x24f5bd0
    PlayerAdjustFeatureRequiredForSpecialtyDistricts();
private:
    GameCore::FeatureTypes m_eFeatureType;  // 0x8
};

} // namespace xp2::GameEffects::Effects
