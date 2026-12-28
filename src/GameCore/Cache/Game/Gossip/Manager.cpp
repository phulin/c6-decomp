#include "GameCore/Cache/Game/Gossip/OccurrenceStringList.hpp"
#include "GameCore/Cache/Game/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include <memory>
#include "EASTL/list.h"
#include "EASTL/vector.h"
#include "FAutoVariableAccess.inl"
#include "GameCore/Cache/Game/Gossip/Manager.hpp"
#include "GameCore/Cache/Game/Gossip/OccurenceString.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/Gossip/Occurrence.hpp"
#include "GameCore/Game/Gossip/TurnVisibility.inl"
#include "Platform/Memory.hpp"
#include "au/GameCore/Cache/Game/Gossip/Manager.cpp.h"

namespace GameCore::Cache::Game::Gossip {

constexpr auto SOURCE_FILE = "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.cpp";

// Linux XP2 RVA 0x2756000
Manager::Manager() {
    m_pkEmptyVisibility = TurnVisibilityRef(
        new (Platform::GetMemBlockType(), SOURCE_FILE, 47, 0x33, 0) GameCore::Game::Gossip::TurnVisibility);
}


// Linux XP2 RVA 0x2756130
void Manager::Initialize(const GameCore::Game::Gossip::Manager* pkParent) {
    m_pkParent = pkParent;
    Update(pkParent, false, false);
}

// Linux XP2 RVA 0x2756140
void Manager::Update(const GameCore::Game::Gossip::Manager* pkParent, bool, bool) {
    // Gossip is only ever added, so copy just what is new.
    const auto& kItems = pkParent->m_gossipItems;
    const uint uiItems = kItems.size();
    uint uiHave = m_gossipItems.size();
    if (uiItems > uiHave) {
        auto itItem = kItems.begin();
        for (; uiHave; --uiHave) ++itItem;
        for (; itItem != kItems.end(); ++itItem) m_gossipItems.push_back(*itItem);
    }

    const auto& vVisibilities = pkParent->m_turnVisibilities.get();
    const uint uiVisibilities = vVisibilities.size();
    for (uint i = m_turnVisibilities.size(); i < uiVisibilities; ++i) {
        const TurnVisibilityRef pkVisibility(new (Platform::GetMemBlockType(), SOURCE_FILE, 96, 0x33, 0)
                                                 GameCore::Game::Gossip::TurnVisibility(vVisibilities[i]));
        m_turnVisibilities.push_back(pkVisibility);
    }
}

// Linux XP2 RVA 0x27562e0
void Manager::Uninitialize() {
    m_gossipItems.clear();
    m_turnVisibilities.clear();
    m_kCachedStrings.clear();
}

} // namespace GameCore::Cache::Game::Gossip

namespace GameCore::Cache::Game::Gossip {
Manager::~Manager() = default;
}

namespace GameCore::Cache::Game::Gossip {

} // namespace GameCore::Cache::Game::Gossip

namespace GameCore::Cache::Game::Gossip {

} // namespace GameCore::Cache::Game::Gossip

namespace GameCore::Cache::Game::Gossip {

} // namespace GameCore::Cache::Game::Gossip

namespace GameCore::Cache::Game::Gossip {

// Linux XP2 RVA 0x2756690
GameCore::Cache::Game::Gossip::OccurrenceStringList & Manager::GetVisibleGossipStrings(GameCore::PlayerTypes eViewingPlayer, GameCore::PlayerTypes eViewedPlayer) {
    m_kCachedStrings.SetViewingPlayer(eViewingPlayer);
    m_kCachedStrings.SetViewedPlayer(eViewedPlayer);
    PopulateVisibileGossipStringList(m_kCachedStrings);
    return m_kCachedStrings;
}

} // namespace GameCore::Cache::Game::Gossip
