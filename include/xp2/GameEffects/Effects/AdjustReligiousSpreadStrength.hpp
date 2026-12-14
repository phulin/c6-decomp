#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BeliefEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustReligiousSpreadStrength : public GameEffects::Effects::BeliefEffect {
public:
    // XP2 declaration 0x2353be0
    static const char * GetTypeName();
    // XP2 declaration 0x2353bf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432920
    virtual ~AdjustReligiousSpreadStrength();
    // XP2 declaration 0x24aa460
    AdjustReligiousSpreadStrength();
private:
    int m_iSpreadMultiplier;  // 0x8
    GameCore::TechTypes m_eSpreadEnhancingTech;  // 0xc
    int m_iTechEnabledSpreadMultiplier;  // 0x10
};

} // namespace xp2::GameEffects::Effects
