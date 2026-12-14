#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/ScenarioVictory.hpp"

namespace GameEffects::Requirements {

class PlayerEnvironment : public Simulation::Requirements::ScenarioRequirement {
public:
    // Linux XP2 RVA 0x251a5c0
    explicit PlayerEnvironment(Simulation::Requirements::ScenarioBindings& data) : Simulation::Requirements::ScenarioRequirement(data) {}
    // Linux XP2 RVA 0x237db20
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_ENVIRONMENT"; }
    ~PlayerEnvironment() override;
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnTurnStarted(int player);
private:
    std::array<Simulation::Requirements::Unsubscribe, 1> handles_{};
    std::int32_t m_iPlotFeatureRemovedValue{};
    std::int32_t m_iNationalParkConstructedValue{};
    std::int32_t m_iForestPlacedValue{};
    std::int32_t m_iOveralExploitationScoreThreshold{};
    bool m_bBelowThreshold{};
};

} // namespace GameEffects::Requirements
