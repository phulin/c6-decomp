#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/ScenarioVictory.hpp"

namespace GameEffects::Requirements {

class PlayerHasGoldenHordeVictory final : public Simulation::Requirements::ScenarioRequirement {
public:
    // Linux XP2 RVA 0x25248b0
    explicit PlayerHasGoldenHordeVictory(Simulation::Requirements::ScenarioBindings& data) : Simulation::Requirements::ScenarioRequirement(data) {}
    // Linux XP2 RVA 0x2381f80
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_GOLDEN_HORDE_VICTORY"; }
private:
    std::array<Simulation::Requirements::Unsubscribe, 1> handles_{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2381fa0
    void PushTextArguments(GameEffects::LocalizedString & str) const;
    static int GetBarbariansKilledNum(const Simulation::Requirements::ScenarioBindings&, int player);
    static int GetBarbariansCampsClearedNum(const Simulation::Requirements::ScenarioBindings&, int player);
    static int GetUnpillagedImprovementNum(const Simulation::Requirements::ScenarioBindings&, int player);
    // XP2 declaration 0x23822f0
    void AddStatusIcon(const char * statusName, GameCore::PlayerTypes localPlayerID, GameEffects::LocalizedString & str, const GameCore::Player::List & aliveMajorPlayers, GameEffects::Requirements::GetHordeScoreFunction scoringFunction) const;
    static int GetBarbariansKilledScore(const Simulation::Requirements::ScenarioBindings&, int player);
    static int GetBarbariansCampsClearedScore(const Simulation::Requirements::ScenarioBindings&, int player);
    static int GetUnpillagedImprovementScore(const Simulation::Requirements::ScenarioBindings&, int player);
    void CalculatePoints(Simulation::Requirements::PlayerStandings&, std::span<const int>, Simulation::Requirements::PlayerMetric) const;
    void FilterByHighestScore(Simulation::Requirements::PlayerStandings&) const;
    bool ContainsPlayer(const Simulation::Requirements::PlayerStandings&, int player) const;
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    ~PlayerHasGoldenHordeVictory() override;
    GameEffects::RequirementState Test() override;
    static int GetPlayerScore(const Simulation::Requirements::ScenarioBindings&, int player);
    void OnGameTurnStarted();
    void AwardPoints(Simulation::Requirements::PlayerStandings&, const Simulation::Requirements::PlayerStandings&) const;
};

} // namespace GameEffects::Requirements
