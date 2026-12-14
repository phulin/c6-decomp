#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AddExpendedGreatPersonTiles : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2343d70
    static const char * GetTypeName();
    // XP2 declaration 0x2343d80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430e90
    virtual ~AddExpendedGreatPersonTiles();
    // XP2 declaration 0x2469ab0
    AddExpendedGreatPersonTiles();
private:
    GameCore::BuildingTypes m_eBuilding;  // 0x8
    GameCore::GreatWorkSlotTypes m_eSlotType;  // 0xc
    int m_iAmount;  // 0x10
};

} // namespace xp2::GameEffects::Effects
