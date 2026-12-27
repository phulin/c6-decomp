#pragma once
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Barbarian/Manager.inl"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Rules/Era/Shared/Instance.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Barbarian/Instance.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
inline int GameCore::Barbarian::ClansManager::GetConversionPointThreshold() const {
    return m_iConversionPointThreshold;
}
namespace GameCore::Barbarian {
inline bool ClansManager::IsActive() {
    return Game::Capabilities::Manager::Get().HasCapability(0x6e293fccu);
}
}
namespace GameCore::Barbarian {
inline void ClansManager::UnsubscribeFromSignals() {
    m_kOnTribeCreated.Unsubscribe();
    m_kOnTribeDestroyed.Unsubscribe();
    m_kOnTribeStoleTech.Unsubscribe();
    m_kOnTribeClaimedUniqueUnit.Unsubscribe();
    m_kOnTribeConvertedToCiv.Unsubscribe();
    m_kOnTribeRaided.Unsubscribe();
    m_kOnTribeHired.Unsubscribe();
    m_kOnTribeBribed.Unsubscribe();
    m_kOnTribeBribeExpired.Unsubscribe();
    m_kOnTribeRansomed.Unsubscribe();
    m_kOnTribeIncited.Unsubscribe();
    m_kOnGameTurnEnded.Unsubscribe();
    m_kOnCityBuilt.Unsubscribe();
}
}
namespace GameCore::Barbarian {
inline int ClansManager::GetUniqueUnitClaimTribe(UnitTypes eUnitType) const {
    if (int(eUnitType) != -1)
        for (const auto& claim : m_aUniqueUnitClaims)
            if (claim.m_eUnitType == eUnitType) return claim.m_iTribeIndex;
    return -1;
}
}
inline void GameCore::Barbarian::ClansManager::OnGameStarted() {
    if (IsActive()) RebuildUniqueUnitClaimList();
}
inline void GameCore::Barbarian::ClansManager::InitializePostLoad() {
    if (IsActive()) RefreshAllTribeConversionValidity();
}
inline int GameCore::Barbarian::ClansManager::CountConversionCandidatesAvailable() const {
    const auto* pkConfiguration = GameCore::Context::Globals::GetConfiguration();
    int iNumCandidates = 0;
    auto itr = pkConfiguration->GetPlayers().begin();
    while (itr != pkConfiguration->GetPlayers().end()) {
        if (int(itr->GetSlotStatus()) == 5) ++iNumCandidates;
        ++itr;
    }
    return iNumCandidates;
}
inline void GameCore::Barbarian::ClansManager::OnTribeCreated(GameCore::Barbarian::Instance * pkTribe) {
    if (!pkTribe) return;
    RefreshAllTribeConversionValidity();
    const int iTribeIndex = pkTribe->GetTribeIndex();
    LogEvent(iTribeIndex, ::String::Basic("CREATED"));
}
inline bool GameCore::Barbarian::ClansManager::CanTribeTrainUnit(
    const GameCore::Barbarian::Instance * pkTribe, GameCore::UnitTypes eUnitType) const {
    if (!pkTribe || int(eUnitType) == -1) return false;
    const int iClaimingTribeIdx = GetUniqueUnitClaimTribe(eUnitType);
    if (iClaimingTribeIdx == pkTribe->GetTribeIndex()) return true;
    return IsUnitAllowedByTribeData(pkTribe, eUnitType);
}
