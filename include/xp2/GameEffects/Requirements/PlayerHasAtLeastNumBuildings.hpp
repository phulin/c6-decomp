#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasAtLeastNumBuildings : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x237f540
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237f550
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x237f7e0
    // XP2 declaration 0x237f890
    virtual ~PlayerHasAtLeastNumBuildings();
private:
    // XP2 declaration 0x237f8b0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x237f900
    void OnBuildingChanged(const GameCore::City::Instance * city, GameCore::BuildingTypes eBuilding);
    int m_Amount;  // 0x88
    GameCore::BuildingTypes m_eBuilding;  // 0x8c
    xp2::Type<"GameCore::Message::Handle"> m_OnBuildingConstructed;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnBuildingDestroyed;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_OnBuildingPillageChanged;  // 0xb0
};

} // namespace xp2::GameEffects::Requirements
