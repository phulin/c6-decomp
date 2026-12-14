#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantUnitFeatureYield : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x236dd80
    static const char * GetTypeName();
    // XP2 declaration 0x236dd90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434970
    virtual ~GrantUnitFeatureYield();
    // XP2 declaration 0x24f0510
    GrantUnitFeatureYield();
private:
    GameCore::FeatureTypes m_FeatureType;  // 0x8
    GameCore::YieldTypes m_YieldType;  // 0xc
    int m_Amount;  // 0x10
};

} // namespace xp2::GameEffects::Effects
