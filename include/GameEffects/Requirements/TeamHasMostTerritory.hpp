#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/ScenarioVictory.hpp"

namespace GameEffects::Requirements {

class TeamHasMostTerritory final : public Simulation::Requirements::ScenarioRequirement {
public:
    // Linux XP2 RVA 0x2553c40
    explicit TeamHasMostTerritory(Simulation::Requirements::ScenarioBindings& data) : Simulation::Requirements::ScenarioRequirement(data) {}
    // Linux XP2 RVA 0x2394ba0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_TEAM_HAS_MOST_TERRITORY"; }
private:
    std::array<Simulation::Requirements::Unsubscribe, 1> handles_{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2394bc0
    void PushTextArguments(GameEffects::LocalizedString & str) const;
    static int GetTerritorySize(const Simulation::Requirements::ScenarioBindings&, int player);
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    ~TeamHasMostTerritory() override;
    GameEffects::RequirementState Test() override;
    void OnGameTurnStarted();
};

} // namespace GameEffects::Requirements
