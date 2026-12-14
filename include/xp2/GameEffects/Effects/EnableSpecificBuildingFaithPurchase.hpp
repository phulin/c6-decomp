#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class EnableSpecificBuildingFaithPurchase : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23695d0
    static const char * GetTypeName();
    // XP2 declaration 0x23695e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434290
    virtual ~EnableSpecificBuildingFaithPurchase();
    // XP2 declaration 0x24e0990
    EnableSpecificBuildingFaithPurchase();
private:
    GameCore::BuildingTypes m_eBuilding;  // 0x8
};

} // namespace xp2::GameEffects::Effects
