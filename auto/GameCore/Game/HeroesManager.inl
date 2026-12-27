#pragma once
#include "GameCore/Game/HeroesManager.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Manager.inl"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Unit/Manager.hpp"
namespace GameCore::Game {
inline bool HeroesManager::IsActive() {
    return Capabilities::Manager::Get().HasCapability(0x82ef2304u);
}
}
namespace GameCore::Game {
inline void HeroesManager::InitializePostLoad() {
    RebuildValidHeroClasses();
    ValidatePlayerHeroDiscoveryOrders(false);
}
}
namespace GameCore::Game {
inline PlayerTypes HeroesManager::GetHeroClaimPlayer(const HeroClassTypes eHeroClassType) const {
    if (static_cast<int>(eHeroClassType) < 0)
        return PlayerTypes(-1);
    const auto& claimPlayers = m_abHeroClaimPlayers.get();
    if (static_cast<int>(claimPlayers.size()) <= static_cast<int>(eHeroClassType))
        return PlayerTypes(-1);
    return PlayerTypes(claimPlayers[static_cast<uint>(eHeroClassType)]);
}
}
namespace GameCore::Game {
inline bool HeroesManager::IsHeroProject(const ProjectTypes eProject) const {
    return GetProjectHeroClass(eProject) != HeroClassTypes(-1);
}
}
namespace GameCore::Game {
inline void HeroesManager::OnGameStarted() {
    RebuildValidHeroClasses();
}
}
namespace GameCore::Game {
inline bool HeroesManager::IsHeroUnitSpawnAtHolySite(GameCore::UnitTypes) const {
    return false;
}
}
