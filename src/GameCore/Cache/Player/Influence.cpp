#include "FixedPointT.inl"
#include "GameCore/Cache/Player/Influence.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/PlayerInfluence/EventStream/Entry.hpp"
#include "GameCore/Player/Influence.hpp"
#include "au/GameCore/Cache/Player/Influence.cpp.h"



namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27de5b0
Influence::Influence(GameCore::Cache::Player::Instance * pkPlayer)
    : m_pkPlayer(pkPlayer) {}

// Linux XP2 RVA 0x27de760
void Influence::Update(const GameCore::Cache::PlayerInfluence::EventStream::Entry & kEventData, bool) {
    m_Variants = kEventData.m_kVariants;
}

// Linux XP2 RVA 0x27de770
bool Influence::CanGiveInfluence() const {
    return m_Variants.m_bCanGiveInfluence;
}

// Linux XP2 RVA 0x27de780
bool Influence::CanGiveTokensToPlayer(GameCore::PlayerTypes eToPlayer) const {
    return m_Variants.m_abCanGiveInfluenceToPlayer[static_cast<int>(eToPlayer)];
}

// Linux XP2 RVA 0x27de7e0
int Influence::GetPointsThreshold() const {
    return m_Variants.m_iPointsThreshold;
}

// Linux XP2 RVA 0x27de7f0
int Influence::GetTokensPerThreshold() const {
    return m_Variants.m_iTokensPerThreshold;
}

// Linux XP2 RVA 0x27de800
int Influence::GetTokensToGive() const {
    return m_Variants.m_iTokensToGive;
}

// Linux XP2 RVA 0x27de8d0
bool Influence::CanReceiveInfluence() const {
    return m_Variants.m_bCanReceiveInfluence;
}

// Linux XP2 RVA 0x27de8e0
GameCore::PlayerTypes Influence::GetSuzerain() const {
    return m_Variants.m_eSuzerainPlayer;
}

// Linux XP2 RVA 0x27de8f0
bool Influence::IsSuzerainUniqueBonusDisabled() const {
    return m_Variants.m_bIsSuzerainUniqueBonusDisabled;
}

// Linux XP2 RVA 0x27de900
int Influence::GetTokensReceived(GameCore::PlayerTypes eFromPlayer) const {
    return m_Variants.m_aiTokensReceived[static_cast<int>(eFromPlayer)];
}

// Linux XP2 RVA 0x27de920
int Influence::GetMostTokensReceived() const {
    return m_Variants.m_iMostTokensReceived;
}

// Linux XP2 RVA 0x27de930
int Influence::GetLevyTurnCounter() const {
    return m_Variants.m_iLevyTurnCounter;
}

// Linux XP2 RVA 0x27de940
int Influence::GetLevyTurnLimit() const {
    return m_Variants.m_iLevyTurnLimit;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {


} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27de7a0
GameCore::FixedPoint Influence::GetPointsEarned() const {
    return m_Variants.m_xPointsEarned;
}

// Linux XP2 RVA 0x27de7c0
GameCore::FixedPoint Influence::GetPointsPerTurn() const {
    return m_Variants.m_xPointsPerTurn;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27de810
bool Influence::CanLevyMilitary(GameCore::PlayerTypes subjectPlayer) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetInfluence().CanLevyMilitary(subjectPlayer);
}

// Linux XP2 RVA 0x27de840
int Influence::GetLevyMilitaryCost(GameCore::PlayerTypes subjectPlayer) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetInfluence().GetLevyMilitaryCost(subjectPlayer);
}

// Linux XP2 RVA 0x27de870
bool Influence::IsGivingTokensConsidered() const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetInfluence().IsGivingTokensConsidered();
}

// Linux XP2 RVA 0x27de8a0
void Influence::SetGivingTokensConsidered(bool bConsidered) {
    GameCore::Context::Globals::EditPlayer(m_pkPlayer->GetID()).EditInfluence().SetGivingTokensConsidered(bConsidered);
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

Influence::~Influence() = default;

} // namespace GameCore::Cache::Player

void GameCore::Cache::Player::Influence::Uninitialize() {
}
