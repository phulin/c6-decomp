#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityAllowedImprovement : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a2740
    static const char * GetTypeName();
    // XP2 declaration 0x23a2750
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24359b0
    virtual ~AdjustCityAllowedImprovement();
    // XP2 declaration 0x25771f0
    AdjustCityAllowedImprovement();
private:
    GameCore::ImprovementTypes m_eImprovement;  // 0x8
};

} // namespace xp2::GameEffects::Effects
