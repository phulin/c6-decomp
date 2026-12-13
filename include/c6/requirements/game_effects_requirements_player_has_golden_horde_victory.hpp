#pragma once

#include "c6/requirements.hpp"

namespace c6::requirements {

class PlayerHasGoldenHordeVictory : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x25248b0
    PlayerHasGoldenHordeVictory() = default;
    // Linux XP2 RVA 0x2381f80
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_GOLDEN_HORDE_VICTORY"; }
private:
    Unsubscribe m_OnGameTurnIncrementedEventHandle{};
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasGoldenHordeVictory
namespace GameEffects::Requirements {
class PlayerHasGoldenHordeVictory : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2382680
    // XP2 declaration 0x23826e0
    virtual ~PlayerHasGoldenHordeVictory();  // virtual slot 0
    // XP2 declaration 0x2381f90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2381fa0
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;  // virtual slot 21
private:
    // XP2 declaration 0x23825d0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x2382700
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x2382a60
    void OnGameTurnStarted();
    // No separate body
    void OnUnitCreatedOrDestroyed(GameCore::Unit::Instance *);
    // XP2 declaration 0x23824e0
    void FilterByHighestScore(GameEffects::Requirements::PlayerScoreVec & player_scores) const;
    // XP2 declaration 0x2382580
    bool ContainsPlayer(GameEffects::Requirements::PlayerScoreVec & player_scores, GameCore::PlayerTypes player) const;
    // XP2 declaration 0x23822f0
    void AddStatusIcon(const char * statusName, GameCore::PlayerTypes localPlayerID, GameEffects::LocalizedString & str, const GameCore::Player::List & aliveMajorPlayers, GameEffects::Requirements::GetHordeScoreFunction scoringFunction) const;
    // XP2 declaration 0x23823f0
    void CalculatePoints(GameEffects::Requirements::PlayerScoreVec & player_points, const GameCore::Player::List & playerList, GameEffects::Requirements::GetHordeScoreFunction scoringFunction) const;
    // XP2 declaration 0x2382b00
    void AwardPoints(GameEffects::Requirements::PlayerScoreVec & player_points, GameEffects::Requirements::PlayerScoreVec & player_curScores) const;
    // XP2 declaration 0x23822c0
    static int GetBarbariansKilledNum(const GameCore::Player::Instance * p);
    // XP2 declaration 0x23822d0
    static int GetBarbariansCampsClearedNum(const GameCore::Player::Instance * p);
    // XP2 declaration 0x23822e0
    static int GetUnpillagedImprovementNum(const GameCore::Player::Instance * p);
    // XP2 declaration 0x23823c0
    static int GetBarbariansKilledScore(const GameCore::Player::Instance * p);
    // XP2 declaration 0x23823d0
    static int GetBarbariansCampsClearedScore(const GameCore::Player::Instance * p);
    // XP2 declaration 0x23823e0
    static int GetUnpillagedImprovementScore(const GameCore::Player::Instance * p);
    // XP2 declaration 0x2382a50
    static int GetPlayerScore(const GameCore::Player::Instance * p);
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;  // offset 0x88
};
}
#endif // XP2 scaffold
