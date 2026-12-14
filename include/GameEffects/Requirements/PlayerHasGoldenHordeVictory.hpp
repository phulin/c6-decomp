#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/ScenarioVictory.hpp"

namespace c6::requirements {

class PlayerHasGoldenHordeVictory final : public ScenarioRequirement {
public:
    // Linux XP2 RVA 0x25248b0
    explicit PlayerHasGoldenHordeVictory(ScenarioBindings& data) : ScenarioRequirement(data) {}
    // Linux XP2 RVA 0x2381f80
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_GOLDEN_HORDE_VICTORY"; }
private:
    std::array<Unsubscribe, 1> handles_{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2381fa0
    void PushTextArguments(GameEffects::LocalizedString & str) const;
    static int GetBarbariansKilledNum(const ScenarioBindings&, int player);
    static int GetBarbariansCampsClearedNum(const ScenarioBindings&, int player);
    static int GetUnpillagedImprovementNum(const ScenarioBindings&, int player);
    // XP2 declaration 0x23822f0
    void AddStatusIcon(const char * statusName, GameCore::PlayerTypes localPlayerID, GameEffects::LocalizedString & str, const GameCore::Player::List & aliveMajorPlayers, GameEffects::Requirements::GetHordeScoreFunction scoringFunction) const;
    static int GetBarbariansKilledScore(const ScenarioBindings&, int player);
    static int GetBarbariansCampsClearedScore(const ScenarioBindings&, int player);
    static int GetUnpillagedImprovementScore(const ScenarioBindings&, int player);
    void CalculatePoints(PlayerStandings&, std::span<const int>, PlayerMetric) const;
    void FilterByHighestScore(PlayerStandings&) const;
    bool ContainsPlayer(const PlayerStandings&, int player) const;
    bool OnInitialize(const Parameters&) override;
    ~PlayerHasGoldenHordeVictory() override;
    State Test() override;
    static int GetPlayerScore(const ScenarioBindings&, int player);
    void OnGameTurnStarted();
    void AwardPoints(PlayerStandings&, const PlayerStandings&) const;
};

} // namespace c6::requirements
