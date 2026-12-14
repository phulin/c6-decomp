#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/ScenarioVictory.hpp"

namespace c6::requirements {

class PlayerHasCompStompVictory final : public ScenarioRequirement {
public:
    // Linux XP2 RVA 0x2521b80
    explicit PlayerHasCompStompVictory(ScenarioBindings& data) : ScenarioRequirement(data) {}
    // Linux XP2 RVA 0x2380450
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_COMP_STOMP_VICTORY"; }
private:
    std::array<Unsubscribe, 2> handles_{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2380470
    void PushTextArguments(GameEffects::LocalizedString & str) const;
    static int GetAICitiesCaptured(const ScenarioBindings&, int player);
    // XP2 declaration 0x23805f0
    void AddStatusIcon(const char * statusName, GameCore::PlayerTypes localPlayerID, GameEffects::LocalizedString & str, const GameCore::Player::List & aliveMajorPlayers, GameEffects::Requirements::GetCompStompScoreFunction scoringFunction) const;
    bool OnInitialize(const Parameters&) override;
    ~PlayerHasCompStompVictory() override;
    State Test() override;
    void CalculatePoints(PlayerStandings&, std::span<const int>, PlayerMetric) const;
    void FilterByHighestScore(PlayerStandings&) const;
    bool ContainsPlayer(const PlayerStandings&, int player) const;
    State ScoreTieBreaker(const PlayerStandings&, int owner);
    void OnGameTurnStarted();
    void OnCityConquered();
    void AwardPoints(PlayerStandings&, const PlayerStandings&) const;
    static int GetCivScore(const ScenarioBindings&, int player);
};

} // namespace c6::requirements
