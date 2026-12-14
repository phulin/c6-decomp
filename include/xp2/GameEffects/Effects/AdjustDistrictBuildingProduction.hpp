#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDistrictBuildingProduction : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23cff10
    static const char * GetTypeName();
    // XP2 declaration 0x23cff20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437890
    virtual ~AdjustDistrictBuildingProduction();
    // XP2 declaration 0x25f1020
    AdjustDistrictBuildingProduction();
private:
    GameCore::DistrictTypes m_DistrictType;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
