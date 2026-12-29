#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }

#include "CivTech/Libs/Types/Types_FastDelegate.h"

namespace GameEffects::Requirements {

using GetHordeScoreFunction = fastdelegate::FastDelegate1<const GameCore::Player::Instance *, int>;

} // namespace GameEffects::Requirements

namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasCompStompVictory.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerHasGoldenHordeVictory final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;
public:
    // XP2 declaration 0x2382680
    // XP2 declaration 0x23826e0
    virtual ~PlayerHasGoldenHordeVictory();
    // XP2 declaration 0x2381f80
    static const char * GetTypeName();
    // XP2 declaration 0x2381f90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2381fa0
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
private:
    // XP2 declaration 0x23825d0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2382700
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2382a60
    void OnGameTurnStarted();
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
};

} // namespace GameEffects::Requirements
