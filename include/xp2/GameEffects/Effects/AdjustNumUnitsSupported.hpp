#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustNumUnitsSupported : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x234de10
    static const char * GetTypeName();
    // XP2 declaration 0x234de20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431f60
    virtual ~AdjustNumUnitsSupported();
    // XP2 declaration 0x2492140
    AdjustNumUnitsSupported();
private:
    GameCore::BuildingTypes m_eBuildingType;  // 0x8
    int m_iAmount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
