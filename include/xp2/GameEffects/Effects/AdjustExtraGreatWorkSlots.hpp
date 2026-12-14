#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustExtraGreatWorkSlots : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x234b6c0
    static const char * GetTypeName();
    // XP2 declaration 0x234b6d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431b00
    virtual ~AdjustExtraGreatWorkSlots();
    // XP2 declaration 0x2487f30
    AdjustExtraGreatWorkSlots();
private:
    GameCore::BuildingTypes m_eBuilding;  // 0x8
    GameCore::GreatWorkSlotTypes m_eSlotType;  // 0xc
    int m_iAmount;  // 0x10
};

} // namespace xp2::GameEffects::Effects
