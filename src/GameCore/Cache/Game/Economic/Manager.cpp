#include "EASTL/vector.h"
#include "GameCore/Cache/Game/Economic/Manager.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Economic/PlayerCorporation.hpp"
#include "GameCore/Game/Economic/PlayerIndustry.hpp"
#include "GameCore/Game/Economic/ResourceMonopolySummary.hpp"
#include "au/GameCore/Cache/Game/Economic/Manager.cpp.h"

namespace GameCore::Cache::Game::Economic {













} // namespace GameCore::Cache::Game::Economic

#ifdef _MSC_VER
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "auto/GameCore/Game/Economic/Manager.inl"

namespace GameCore::Cache::Game::Economic {

bool Manager::GetMapResourceList(ResourceArray& out) const {
    for (uint i = 0; i < m_kValues.m_aMapResources.size(); ++i)
        out.push_back(m_kValues.m_aMapResources[i]);
    return out.size() != 0;
}

int Manager::GetNumControlledResources(PlayerTypes player, ResourceTypes resource) const {
    return m_kValues.m_aPlayerControlledResources[static_cast<uint>(player)][static_cast<uint>(resource)];
}

PlayerTypes Manager::GetResourceMonopolyPlayer(ResourceTypes resource) const {
    return m_kValues.m_aResourceMonopolies[static_cast<uint>(resource)].m_ePlayer;
}

bool Manager::IsResourceMonopoly(ResourceTypes resource) const {
    return GetResourceMonopolyPlayer(resource) != PlayerTypes(-1);
}

::String::BasicU8 Manager::GetCorporationName(PlayerTypes player, ResourceTypes resource) const {
    if (player != PlayerTypes(-1) && resource != ResourceTypes(-1)) {
        for (const auto corporation : m_kValues.m_aPlayerCorporations)
            if (corporation.m_ePlayer == player && corporation.m_eResource == resource)
                return corporation.m_sName;
    }
    return ::String::BasicU8(::String::Base<::String::UTF8>::EmptyString);
}

void Manager::GetPlayerIndustries(PlayerTypes player, ResourceArray& out) const {
    if (player == PlayerTypes(-1)) return;
    out.clear();
    for (const auto item : m_kValues.m_aPlayerIndustries)
        if (item.m_ePlayer == player) out.push_back(static_cast<int>(item.m_eResource));
}

bool Manager::HasIndustry(PlayerTypes player) const {
    if (player != PlayerTypes::NO_PLAYER) {
        for (const auto item : m_kValues.m_aPlayerIndustries)
            if (item.m_ePlayer == player) return true;
    }
    return false;
}

bool Manager::HasIndustryOf(PlayerTypes player, ResourceTypes resource) const {
    if (player != PlayerTypes::NO_PLAYER) {
        for (const auto item : m_kValues.m_aPlayerIndustries)
            if (item.m_ePlayer == player && item.m_eResource == resource) return true;
    }
    return false;
}

bool Manager::CanHaveIndustry(PlayerTypes player, ResourceTypes resource) const {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    bool result = false;
    if (player != PlayerTypes(-1))
        result = GameCore::Game::Economic::Manager::Get().CanHaveIndustry(player, resource, nullptr);
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return result;
}

void Manager::GetPlayerCorporations(PlayerTypes player, ResourceArray& out) const {
    if (player == PlayerTypes(-1)) return;
    out.clear();
    for (const auto item : m_kValues.m_aPlayerCorporations)
        if (item.m_ePlayer == player) out.push_back(static_cast<int>(item.m_eResource));
}

bool Manager::HasCorporation(PlayerTypes player) const {
    if (player != PlayerTypes::NO_PLAYER) {
        for (const auto item : m_kValues.m_aPlayerCorporations)
            if (item.m_ePlayer == player) return true;
    }
    return false;
}

bool Manager::HasCorporationOf(PlayerTypes player, ResourceTypes resource) const {
    if (player != PlayerTypes::NO_PLAYER) {
        for (const auto item : m_kValues.m_aPlayerCorporations)
            if (item.m_ePlayer == player && item.m_eResource == resource) return true;
    }
    return false;
}

bool Manager::CanHaveCorporation(PlayerTypes player, ResourceTypes resource) const {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    bool result = false;
    if (player != PlayerTypes(-1))
        result = GameCore::Game::Economic::Manager::Get().CanHaveCorporation(player, resource, nullptr);
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return result;
}

} // namespace GameCore::Cache::Game::Economic
#endif
