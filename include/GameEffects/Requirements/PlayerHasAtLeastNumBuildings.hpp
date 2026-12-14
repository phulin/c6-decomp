#pragma once

#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameCore::City { struct Instance; }

namespace Simulation::Requirements {

struct Scenario;

}

namespace GameEffects::Requirements {

class PlayerHasAtLeastNumBuildings : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x251ec60
    PlayerHasAtLeastNumBuildings() = default;
    // Linux XP2 RVA 0x237f530
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_AT_LEAST_NUM_BUILDINGS"; }
    explicit PlayerHasAtLeastNumBuildings(Simulation::Requirements::Scenario& data) : data_(&data) {}
    static void GetTypeInfo(GameEffects::TypeInfo&);
    ~PlayerHasAtLeastNumBuildings() override;
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
private:
    Simulation::Requirements::Scenario* data_ = nullptr;
    std::int32_t m_Amount{};
    std::int32_t m_eBuilding{};
    Simulation::Requirements::Unsubscribe m_OnBuildingConstructed{};
    Simulation::Requirements::Unsubscribe m_OnBuildingDestroyed{};
    Simulation::Requirements::Unsubscribe m_OnBuildingPillageChanged{};
    void OnBuildingChanged(const GameCore::City::Instance* city, int);
};

} // namespace GameEffects::Requirements
