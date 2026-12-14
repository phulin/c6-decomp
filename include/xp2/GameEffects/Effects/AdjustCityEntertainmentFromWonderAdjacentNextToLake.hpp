#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityEntertainmentFromWonderAdjacentNextToLake : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2346700
    static const char * GetTypeName();
    // XP2 declaration 0x2346710
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431260
    virtual ~AdjustCityEntertainmentFromWonderAdjacentNextToLake();
    // XP2 declaration 0x2472790
    AdjustCityEntertainmentFromWonderAdjacentNextToLake();
private:
    GameCore::BuildingTypes m_eBuildingType;  // 0x8
};

} // namespace xp2::GameEffects::Effects
