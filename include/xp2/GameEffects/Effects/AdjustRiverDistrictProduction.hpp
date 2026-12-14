#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustRiverDistrictProduction : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2353ec0
    static const char * GetTypeName();
    // XP2 declaration 0x2353ed0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432960
    virtual ~AdjustRiverDistrictProduction();
    // XP2 declaration 0x24aaf20
    AdjustRiverDistrictProduction();
private:
    GameCore::DistrictTypes m_District;  // 0x8
    int m_ProductionModifier;  // 0xc
};

} // namespace xp2::GameEffects::Effects
