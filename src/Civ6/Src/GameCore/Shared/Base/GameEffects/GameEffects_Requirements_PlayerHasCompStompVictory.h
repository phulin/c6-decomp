#pragma once

#include <memory>
#include <tuple>
#include <vector>

namespace GameCore::Player { class Instance; }

namespace GameEffects::Requirements {

using PlayerScore = std::tuple<GameCore::Player::Instance *, int>;

} // namespace GameEffects::Requirements

namespace GameCore::Player { class Instance; }

namespace GameEffects::Requirements {

using PlayerScoreVec = std::vector<std::tuple<GameCore::Player::Instance *, int>, std::allocator<std::tuple<GameCore::Player::Instance *, int> > >;

} // namespace GameEffects::Requirements

namespace GameCore::Player { class Instance; }

#include "CivTech/Libs/Types/Types_FastDelegate.h"

namespace GameEffects::Requirements {

using GetCompStompScoreFunction = fastdelegate::FastDelegate1<const GameCore::Player::Instance *, int>;

} // namespace GameEffects::Requirements

namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerHasCompStompVictory final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;
    GameCore::Message::Handle m_OnCityConqueredEventHandle;
public:
    // XP2 declaration 0x2380800
    // XP2 declaration 0x2380880
    virtual ~PlayerHasCompStompVictory();
    // XP2 declaration 0x2380450
    static const char * GetTypeName();
    // XP2 declaration 0x2380460
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2380470
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
private:
    // XP2 declaration 0x23806c0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23808a0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2380dc0
    void OnGameTurnStarted();
    // XP2 declaration 0x2380dd0
    void OnCityConquered();
    void OnUnitCreatedOrDestroyed(GameCore::Unit::Instance *);
    // XP2 declaration 0x2380b70
    void FilterByHighestScore(GameEffects::Requirements::PlayerScoreVec & player_scores) const;
    // XP2 declaration 0x2380c10
    bool ContainsPlayer(GameEffects::Requirements::PlayerScoreVec & player_scores, GameCore::PlayerTypes player) const;
    // XP2 declaration 0x23805f0
    void AddStatusIcon(const char * statusName, GameCore::PlayerTypes localPlayerID, GameEffects::LocalizedString & str, const GameCore::Player::List & aliveMajorPlayers, GameEffects::Requirements::GetCompStompScoreFunction scoringFunction) const;
    // XP2 declaration 0x2380a80
    void CalculatePoints(GameEffects::Requirements::PlayerScoreVec & player_points, const GameCore::Player::List & playerList, GameEffects::Requirements::GetCompStompScoreFunction scoringFunction) const;
    // XP2 declaration 0x2380e70
    void AwardPoints(GameEffects::Requirements::PlayerScoreVec & player_points, GameEffects::Requirements::PlayerScoreVec & player_curScores) const;
    // XP2 declaration 0x2380c60
    GameEffects::RequirementState ScoreTieBreaker(GameEffects::Requirements::PlayerScoreVec & tiedPlayers, GameCore::PlayerTypes ownerPlayerID);
    // XP2 declaration 0x23805d0
    static int GetAICitiesCaptured(const GameCore::Player::Instance * p);
    // XP2 declaration 0x2380eb0
    static int GetCivScore(const GameCore::Player::Instance * p);
};

} // namespace GameEffects::Requirements
