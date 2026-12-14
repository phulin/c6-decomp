#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/ScenarioVictory.hpp"

namespace GameEffects::Requirements {

class EraIs : public Simulation::Requirements::ScenarioRequirement {
public:
    // Linux XP2 RVA 0x250cb80
    explicit EraIs(Simulation::Requirements::ScenarioBindings& data) : Simulation::Requirements::ScenarioRequirement(data) {}
    // Linux XP2 RVA 0x23796f0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_ERA_IS"; }
    ~EraIs() override;
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnGameEraChanged(int old_era, int new_era);
    void OnPlayerChangeEra(int player, int old_era, int new_era);
private:
    std::array<Simulation::Requirements::Unsubscribe, 1> handles_{};
    std::int32_t m_EraChronologyIndex{};
};

} // namespace GameEffects::Requirements
