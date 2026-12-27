#pragma once
#include "GameCore/Game/Economic/Manager.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Map/Improvement/Instance.hpp"
#include "GameCore/Game/Economic/ResourceMonopolySummary.hpp"
#include "GameCore/Game/Economic/PlayerIndustry.hpp"
#include "GameCore/Game/Economic/PlayerCorporation.hpp"
namespace GameCore::Game::Economic {
inline bool Manager::IsActive() const {
    return Capabilities::Manager::Get().HasCapability(0x10c40410u);
}
}
namespace GameCore::Game::Economic {
inline void Manager::UnsubscribeFromSignals() {
    m_kOnImprovementConstructedHandle.Unsubscribe();
    m_kOnImprovementPillagedHandle.Unsubscribe();
    m_kOnImprovementRepairedHandle.Unsubscribe();
    m_kOnImprovementDestroyedHandle.Unsubscribe();
    m_kOnImprovementDestroyedByUnitHandle.Unsubscribe();
    m_kOnTechResearchedHandle.Unsubscribe();
    m_kOnCityTransferredHandle.Unsubscribe();
    m_kOnResourceVisibilityChanged.Unsubscribe();
}
}
namespace GameCore::Game::Economic {
inline void Manager::OnResourceVisibilityChanged(GameCore::Player::Instance * player,
                                          GameCore::ResourceTypes resource) {
    if (player && resource != GameCore::ResourceTypes::NO_RESOURCE) RecalculateValues();
}
}
namespace GameCore::Game::Economic {
inline int Manager::GetNumControlledResources(GameCore::PlayerTypes player,
                                       GameCore::ResourceTypes resource) const {
    return m_aPlayerControlledResources.get()[static_cast<unsigned int>(player)]
        [static_cast<unsigned int>(resource)];
}
}
namespace GameCore::Game::Economic {
inline int Manager::GetNumResourceType(GameCore::ResourceTypes resource) const {
    return m_aMapResources.get()[static_cast<unsigned int>(resource)];
}
}
namespace GameCore::Game::Economic {
inline void Manager::GetMapResources(eastl::vector<int, eastl::allocator> & buffer) const {
    for (int i = 0; i < m_iNumResources; ++i) {
        int resource = m_aMapResources.get()[static_cast<unsigned int>(i)];
        buffer.push_back(std::move(resource));
    }
}
}
namespace GameCore::Game::Economic {
inline void Manager::GetResourceMonopolies(
    eastl::vector<ResourceMonopolySummary, eastl::allocator> & buffer) const {
    for (unsigned int i = 0; i < m_aResourceMonopolies.get().size(); ++i)
        buffer.push_back(m_aResourceMonopolies.get()[i]);
}
}
namespace GameCore::Game::Economic {
inline int Manager::GetNumIndustries(GameCore::PlayerTypes player, bool activeOnly) const {
    int count = 0;
    for (const PlayerIndustry & industry : m_aPlayerIndustries.get())
        if (industry.m_ePlayer == player) ++count;
    return count;
}
}
namespace GameCore::Game::Economic {
inline int Manager::GetNumCorporations(GameCore::PlayerTypes player, bool activeOnly) const {
    int count = 0;
    for (PlayerCorporation corporation : m_aPlayerCorporations.get())
        if (corporation.m_ePlayer == player) ++count;
    return count;
}
}
namespace GameCore::Game::Economic {
inline bool Manager::HasIndustryOf(GameCore::PlayerTypes player, GameCore::ResourceTypes resource) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return false;
    for (const PlayerIndustry & industry : m_aPlayerIndustries.get())
        if (industry.m_ePlayer == player && industry.m_eResource == resource) return true;
    return false;
}
}
