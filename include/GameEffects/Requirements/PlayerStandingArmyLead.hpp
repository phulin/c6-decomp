#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/ScenarioVictory.hpp"

namespace GameEffects::Requirements {

class PlayerStandingArmyLead : public Simulation::Requirements::ScenarioRequirement {
public:
    // Linux XP2 RVA 0x2536fb0
    explicit PlayerStandingArmyLead(Simulation::Requirements::ScenarioBindings& data) : Simulation::Requirements::ScenarioRequirement(data) {}
    // Linux XP2 RVA 0x2388e00
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_STANDING_ARMY_LEAD"; }
    ~PlayerStandingArmyLead() override;
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnUnitChanged();
private:
    std::array<Simulation::Requirements::Unsubscribe, 3> handles_{};
    std::int32_t m_MinimumDelta{};
    float m_StrengthRatio{};
};

} // namespace GameEffects::Requirements
