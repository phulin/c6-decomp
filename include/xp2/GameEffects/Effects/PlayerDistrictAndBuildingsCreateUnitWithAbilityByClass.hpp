#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23707f0
    static const char * GetTypeName();
    // XP2 declaration 0x2370800
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434ca0
    virtual ~PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass();
    // XP2 declaration 0x24f86b0
    PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass();
private:
    GameCore::DistrictTypes m_DistrictType;  // 0x8
    GameCore::UnitPromotionClassTypes m_UnitPromotionClassTypes;  // 0xc
    GameCore::UnitAbilityTypes m_UnitAbilityType;  // 0x10
};

} // namespace xp2::GameEffects::Effects
