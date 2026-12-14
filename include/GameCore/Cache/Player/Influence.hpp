#pragma once

#include "xp2/types.hpp"
#include "GameCore/PlayerInfluence/Reflection/Variants1.hpp"

namespace GameCore::Cache::Player {

class Influence {
public:
    Influence(GameCore::Cache::Player::Instance * pkPlayer);
    ~Influence();
    // XP2 declaration 0x27de5d0
    void Initialize(const GameCore::Player::Influence * pkInfluence, bool bInitializeChildObjects);
    // XP2 declaration 0x27de5e0
    void Update(const GameCore::Player::Influence * pkInfluence, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27de630
    void Uninitialize();
    // XP2 declaration 0x27de640
    static void Fill(const GameCore::Player::Influence * pkInfluence, GameCore::PlayerInfluence::Reflection::Variants1 * pkBuffer);
    void Update(const GameCore::Cache::PlayerInfluence::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    bool CanGiveInfluence() const;
    bool CanGiveTokensToPlayer(GameCore::PlayerTypes eToPlayer) const;
    c6::FixedPointT<8> GetPointsEarned() const;
    c6::FixedPointT<8> GetPointsPerTurn() const;
    int GetPointsThreshold() const;
    int GetTokensPerThreshold() const;
    int GetTokensToGive() const;
    // XP2 declaration 0x27de810
    bool CanLevyMilitary(GameCore::PlayerTypes subjectPlayer) const;
    // XP2 declaration 0x27de840
    int GetLevyMilitaryCost(GameCore::PlayerTypes subjectPlayer) const;
    // XP2 declaration 0x27de870
    bool IsGivingTokensConsidered() const;
    // XP2 declaration 0x27de8a0
    void SetGivingTokensConsidered(bool bConsidered);
    bool CanReceiveInfluence() const;
    GameCore::PlayerTypes GetSuzerain() const;
    bool IsSuzerainUniqueBonusDisabled() const;
    int GetTokensReceived(GameCore::PlayerTypes eFromPlayer) const;
    int GetMostTokensReceived() const;
    int GetLevyTurnCounter() const;
    int GetLevyTurnLimit() const;
private:
    GameCore::Cache::Player::Instance * m_pkPlayer;  // 0x0
    GameCore::PlayerInfluence::Reflection::Variants1 m_Variants;  // 0x8
};

} // namespace GameCore::Cache::Player
