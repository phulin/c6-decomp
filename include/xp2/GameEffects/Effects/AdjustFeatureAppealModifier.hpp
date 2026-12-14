#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustFeatureAppealModifier : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x234c050
    static const char * GetTypeName();
    // XP2 declaration 0x234c060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431c10
    virtual ~AdjustFeatureAppealModifier();
    // XP2 declaration 0x24894e0
    AdjustFeatureAppealModifier();
private:
    GameCore::FeatureTypes m_Feature;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
