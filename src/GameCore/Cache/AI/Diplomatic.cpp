#include "GameCore/Cache/AI/Diplomatic.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/PlayerDiplomacy/EventStream/Entry.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "Localization/String.hpp"
#include "au/GameCore/Cache/AI/Diplomatic.cpp.h"

// Linux XP2 RVA 0x27060b0
void GameCore::Cache::AI::Diplomatic::Uninitialize() {
}

namespace GameCore::Cache::AI {

// Linux XP2 RVA 0x2706050
Diplomatic::Diplomatic(GameCore::Cache::Player::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27061b0
void Diplomatic::Update(const GameCore::Cache::PlayerDiplomacy::EventStream::Entry & kEventData, bool) {
    m_kValues = kEventData.m_kAIValues;
}

// Linux XP2 RVA 0x27061d0
int Diplomatic::GetDiplomaticStateIndex(GameCore::PlayerTypes ePlayer) const {
    return m_kValues.m_kVariants.m_iDiplomaticStateIndex[static_cast<int>(ePlayer)];
}

// Linux XP2 RVA 0x27061f0
int Diplomatic::GetDiplomaticScore(GameCore::PlayerTypes ePlayer) const {
    return m_kValues.m_kVariants.m_iDiplomaticScore[static_cast<int>(ePlayer)];
}

// Linux XP2 RVA 0x2706280
GameCore::AI::DiplomaticThreat Diplomatic::GetThreatFrom(GameCore::PlayerTypes ePlayer) const {
    return m_kValues.m_kVariants.m_iKnownThreat[static_cast<int>(ePlayer)];
}

// Linux XP2 RVA 0x27062a0
GameCore::AI::DiplomaticTrust Diplomatic::GetTrustFrom(GameCore::PlayerTypes ePlayer) const {
    return m_kValues.m_kVariants.m_iKnownTrust[static_cast<int>(ePlayer)];
}

} // namespace GameCore::Cache::AI
