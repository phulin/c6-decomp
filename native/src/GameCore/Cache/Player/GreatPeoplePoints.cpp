#include "GameCore/Cache/Player/GreatPeoplePoints.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/PlayerGreatPeoplePoints/EventStream/Entry.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"

// Linux XP2 RVA 0x27dae50
void GameCore::Cache::Player::GreatPeoplePoints::Uninitialize() {
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27dadb0
GreatPeoplePoints::GreatPeoplePoints(GameCore::Cache::Player::Instance * pkPlayer)
    : m_pkPlayer(pkPlayer) {}

// Linux XP2 RVA 0x27daf30
void GreatPeoplePoints::Update(const GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry & kEventData, bool) {
    m_Variants = kEventData.m_kVariants;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27dadc0
GreatPeoplePoints::~GreatPeoplePoints() = default;

} // namespace GameCore::Cache::Player
