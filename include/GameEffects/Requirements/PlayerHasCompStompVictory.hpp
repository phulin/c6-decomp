#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/ScenarioVictory.hpp"

namespace GameEffects::Requirements {

class PlayerHasCompStompVictory final : public Simulation::Requirements::ScenarioRequirement {
public:
    // Linux XP2 RVA 0x2521b80
    explicit PlayerHasCompStompVictory(Simulation::Requirements::ScenarioBindings& data) : Simulation::Requirements::ScenarioRequirement(data) {}
    // Linux XP2 RVA 0x2380450
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_COMP_STOMP_VICTORY"; }
private:
    std::array<Simulation::Requirements::Unsubscribe, 2> handles_{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2380470
    void PushTextArguments(GameEffects::LocalizedString & str) const;
    static int GetAICitiesCaptured(const Simulation::Requirements::ScenarioBindings&, int player);
    // XP2 declaration 0x23805f0
    void AddStatusIcon(const char * statusName, GameCore::PlayerTypes localPlayerID, GameEffects::LocalizedString & str, const GameCore::Player::List & aliveMajorPlayers, GameEffects::Requirements::GetCompStompScoreFunction scoringFunction) const;
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    ~PlayerHasCompStompVictory() override;
    GameEffects::RequirementState Test() override;
    void CalculatePoints(Simulation::Requirements::PlayerStandings&, std::span<const int>, Simulation::Requirements::PlayerMetric) const;
    void FilterByHighestScore(Simulation::Requirements::PlayerStandings&) const;
    bool ContainsPlayer(const Simulation::Requirements::PlayerStandings&, int player) const;
    GameEffects::RequirementState ScoreTieBreaker(const Simulation::Requirements::PlayerStandings&, int owner);
    void OnGameTurnStarted();
    void OnCityConquered();
    void AwardPoints(Simulation::Requirements::PlayerStandings&, const Simulation::Requirements::PlayerStandings&) const;
    static int GetCivScore(const Simulation::Requirements::ScenarioBindings&, int player);
};

} // namespace GameEffects::Requirements
