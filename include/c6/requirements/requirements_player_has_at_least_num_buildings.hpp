#pragma once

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
};

} // namespace c6::requirements
