#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/ScenarioVictory.hpp"

namespace GameEffects::Requirements {

class TeamHasAncientRivalsVictory final : public Simulation::Requirements::ScenarioRequirement {
public:
    // Linux XP2 RVA 0x2550f80
    explicit TeamHasAncientRivalsVictory(Simulation::Requirements::ScenarioBindings& data) : Simulation::Requirements::ScenarioRequirement(data) {}
    // Linux XP2 RVA 0x23922a0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_TEAM_HAS_ANCIENT_RIVALS_VICTORY"; }
private:
    std::array<Simulation::Requirements::Unsubscribe, 1> handles_{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23922c0
    void PushTextArguments(GameEffects::LocalizedString & str) const;
    static int GetNumRevealedHexes(const Simulation::Requirements::ScenarioBindings&, int player);
    static int GetNumTilesPillaged(const Simulation::Requirements::ScenarioBindings&, int player);
    static int GetNumCivicsCompleted(const Simulation::Requirements::ScenarioBindings&, int player);
    static int GetNumWonders(const Simulation::Requirements::ScenarioBindings&, int player);
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    ~TeamHasAncientRivalsVictory() override;
    GameEffects::RequirementState Test() override;
    static int GetScore(const Simulation::Requirements::ScenarioBindings&, int player);
    static int GetPlayerID(const Simulation::Requirements::ScenarioBindings&, int player);
    void OnGameTurnStarted();
};

} // namespace GameEffects::Requirements
