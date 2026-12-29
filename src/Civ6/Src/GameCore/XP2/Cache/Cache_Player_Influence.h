#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Instance; }
namespace GameCore::Cache::PlayerInfluence::EventStream { class Entry; }
namespace GameCore::Player { class Influence; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerInfluence_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::Player {

class Influence {
    GameCore::Cache::Player::Instance * m_pkPlayer;
    GameCore::PlayerInfluence::Reflection::Variants1 m_Variants;
public:
    // XP2 declaration 0x27de5b0
    Influence(GameCore::Cache::Player::Instance * pkPlayer);
    // XP2 declaration 0x27de5c0
    ~Influence();
    // XP2 declaration 0x27de5d0
    void Initialize(const GameCore::Player::Influence * pkInfluence, bool bInitializeChildObjects);
    // XP2 declaration 0x27de630
    void Uninitialize();
    // XP2 declaration 0x27de5e0
    void Update(const GameCore::Player::Influence * pkInfluence, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27de760
    void Update(const GameCore::Cache::PlayerInfluence::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27de770
    bool CanGiveInfluence() const;
    // XP2 declaration 0x27de780
    bool CanGiveTokensToPlayer(GameCore::PlayerTypes eToPlayer) const;
    // XP2 declaration 0x27de7a0
    GameCore::FixedPoint GetPointsEarned() const;
    // XP2 declaration 0x27de7c0
    GameCore::FixedPoint GetPointsPerTurn() const;
    // XP2 declaration 0x27de7e0
    int GetPointsThreshold() const;
    // XP2 declaration 0x27de7f0
    int GetTokensPerThreshold() const;
    // XP2 declaration 0x27de800
    int GetTokensToGive() const;
    // XP2 declaration 0x27de810
    bool CanLevyMilitary(GameCore::PlayerTypes subjectPlayer) const;
    // XP2 declaration 0x27de840
    int GetLevyMilitaryCost(GameCore::PlayerTypes subjectPlayer) const;
    // XP2 declaration 0x27de870
    bool IsGivingTokensConsidered() const;
    // XP2 declaration 0x27de8a0
    void SetGivingTokensConsidered(bool bConsidered);
    // XP2 declaration 0x27de8d0
    bool CanReceiveInfluence() const;
    // XP2 declaration 0x27de8e0
    GameCore::PlayerTypes GetSuzerain() const;
    // XP2 declaration 0x27de8f0
    bool IsSuzerainUniqueBonusDisabled() const;
    // XP2 declaration 0x27de900
    int GetTokensReceived(GameCore::PlayerTypes eFromPlayer) const;
    // XP2 declaration 0x27de920
    int GetMostTokensReceived() const;
    // XP2 declaration 0x27de930
    int GetLevyTurnCounter() const;
    // XP2 declaration 0x27de940
    int GetLevyTurnLimit() const;
    // XP2 declaration 0x27de640
    static void Fill(const GameCore::Player::Influence * pkInfluence, GameCore::PlayerInfluence::Reflection::Variants1 * pkBuffer);
};

} // namespace GameCore::Cache::Player
