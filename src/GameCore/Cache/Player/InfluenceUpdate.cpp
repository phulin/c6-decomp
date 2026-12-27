#include "GameCore/Cache/Player/Influence.hpp"
#include "GameCore/Player/Influence.hpp"
#include "Localization/String.hpp"
#include "au/GameCore/Cache/Player/InfluenceUpdate.cpp.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27de5d0
void Influence::Initialize(const GameCore::Player::Influence* pkSource, bool) { Update(pkSource, false, false); }

// Linux XP2 RVA 0x27de5e0
void Influence::Update(const GameCore::Player::Influence* pkSource, bool, bool bSyncCheck) {
    if (bSyncCheck) {
        GameCore::PlayerInfluence::Reflection::Variants1 kVariants;
        Fill(pkSource, &kVariants);
    }
    Fill(pkSource, &m_Variants);
}

// Linux XP2 RVA 0x27de640
void Influence::Fill(const GameCore::Player::Influence* pkInfluence, GameCore::PlayerInfluence::Reflection::Variants1* pkBuffer) {
    pkBuffer->m_bCanGiveInfluence = pkInfluence->CanGiveInfluence();
    pkBuffer->m_xPointsEarned = pkInfluence->GetPointsEarned();
    pkBuffer->m_xPointsPerTurn = pkInfluence->GetPointsPerTurn();
    pkBuffer->m_iPointsThreshold = pkInfluence->GetPointsThreshold();
    pkBuffer->m_iTokensPerThreshold = pkInfluence->GetTokensPerThreshold();
    pkBuffer->m_iTokensToGive = pkInfluence->GetTokensToGive();
    pkBuffer->m_bCanReceiveInfluence = pkInfluence->CanReceiveInfluence();
    pkBuffer->m_eSuzerainPlayer = pkInfluence->GetSuzerain();
    pkBuffer->m_bIsSuzerainUniqueBonusDisabled = pkInfluence->IsSuzerainUniqueBonusDisabled();
    pkBuffer->m_iMostTokensReceived = pkInfluence->GetMostTokensReceived();
    pkBuffer->m_iLevyTurnCounter = pkInfluence->GetLevyTurnCounter();
    pkBuffer->m_iLevyTurnLimit = pkInfluence->GetLevyTurnLimit();
    for (int i = 0; i < 64; ++i) {
        const auto ePlayer = static_cast<PlayerTypes>(i);
        pkBuffer->m_aiTokensReceived[i] = pkInfluence->GetTokensReceived(ePlayer);
        pkBuffer->m_abCanGiveInfluenceToPlayer[i] = pkInfluence->CanGiveTokensToPlayer(ePlayer);
    }
}

} // namespace GameCore::Cache::Player
