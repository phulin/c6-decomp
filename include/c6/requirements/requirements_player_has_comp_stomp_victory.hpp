#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class PlayerHasCompStompVictory : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2521b80
    PlayerHasCompStompVictory() = default;
    // Linux XP2 RVA 0x2380450
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_COMP_STOMP_VICTORY"; }
private:
    Unsubscribe m_OnGameTurnIncrementedEventHandle{};
    Unsubscribe m_OnCityConqueredEventHandle{};

public:
    // XP2 declaration 0x2380460
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2380470
    void PushTextArguments(GameEffects::LocalizedString & str) const;
    // XP2 declaration 0x23805d0
    static int GetAICitiesCaptured(const GameCore::Player::Instance * p);
    // XP2 declaration 0x23805f0
    void AddStatusIcon(const char * statusName, GameCore::PlayerTypes localPlayerID, GameEffects::LocalizedString & str, const GameCore::Player::List & aliveMajorPlayers, GameEffects::Requirements::GetCompStompScoreFunction scoringFunction) const;
    // XP2 declaration 0x23806c0
    bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2380800
    // XP2 declaration 0x2380880
    void Destruct();
    // XP2 declaration 0x23808a0
    GameEffects::RequirementState Test();
    // XP2 declaration 0x2380a80
    void CalculatePoints(GameEffects::Requirements::PlayerScoreVec & player_points, const GameCore::Player::List & playerList, GameEffects::Requirements::GetCompStompScoreFunction scoringFunction) const;
    // XP2 declaration 0x2380b70
    void FilterByHighestScore(GameEffects::Requirements::PlayerScoreVec & player_scores) const;
    // XP2 declaration 0x2380c10
    bool ContainsPlayer(GameEffects::Requirements::PlayerScoreVec & player_scores, GameCore::PlayerTypes player) const;
    // XP2 declaration 0x2380c60
    GameEffects::RequirementState ScoreTieBreaker(GameEffects::Requirements::PlayerScoreVec & tiedPlayers, GameCore::PlayerTypes ownerPlayerID);
    // XP2 declaration 0x2380dc0
    void OnGameTurnStarted();
    // XP2 declaration 0x2380dd0
    void OnCityConquered();
    // XP2 declaration 0x2380e70
    void AwardPoints(GameEffects::Requirements::PlayerScoreVec & player_points, GameEffects::Requirements::PlayerScoreVec & player_curScores) const;
    // XP2 declaration 0x2380eb0
    static int GetCivScore(const GameCore::Player::Instance * p);
};

} // namespace c6::requirements
