#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class PlayerHasAtLeastNumBuildings : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x251ec60
    PlayerHasAtLeastNumBuildings() = default;
    // Linux XP2 RVA 0x237f530
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_AT_LEAST_NUM_BUILDINGS"; }
private:
    std::int32_t m_Amount{};
    std::int32_t m_eBuilding{};
    Unsubscribe m_OnBuildingConstructed{};
    Unsubscribe m_OnBuildingDestroyed{};
    Unsubscribe m_OnBuildingPillageChanged{};

public:
    // XP2 declaration 0x237f540
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237f550
    bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x237f7e0
    // XP2 declaration 0x237f890
    void Destruct();
    // XP2 declaration 0x237f8b0
    GameEffects::RequirementState Test();
    // XP2 declaration 0x237f900
    void OnBuildingChanged(const GameCore::City::Instance * city, GameCore::BuildingTypes eBuilding);
};

} // namespace c6::requirements
