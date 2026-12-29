#include "auto/GameCore/Cache/Player/Instance.inl"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Cache/AI/Diplomatic.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/PlayerDiplomacy/EventStream/Entry.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "Localization/String.hpp"
#include "au/GameCore/Cache/AI/Diplomatic.cpp.h"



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

void GameCore::Cache::AI::Diplomatic::Uninitialize() {
}

namespace GameCore::Cache::AI {

// Linux XP2 RVA 0x2706210
std::vector<std::pair<FixedPointT<8>, Localization::String>, std::allocator<std::pair<FixedPointT<8>, Localization::String> > > Diplomatic::GetDiplomaticModifiers(GameCore::PlayerTypes player) const {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    auto diplomaticModifiers = GameCore::Context::Globals::GetPlayer(m_pkParent->GetID()).GetDiplomaticAI().GetDiplomaticModifiers(player);
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return diplomaticModifiers;
}

} // namespace GameCore::Cache::AI
