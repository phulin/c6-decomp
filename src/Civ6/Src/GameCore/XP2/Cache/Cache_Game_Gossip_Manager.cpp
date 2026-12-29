#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Reconstruction/inc/GameCore/Cache/Game/Functions.hpp"
#include <memory>
#include "EASTL/list.h"
#include "EASTL/vector.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.parts/Occurrence.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/RegistrationEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"

namespace GameCore::Cache::Game::Gossip {

// Linux XP2 RVA 0x2755ff0
void OccurrenceStringList::SetViewedPlayer(GameCore::PlayerTypes ePlayer) {
    if (m_eViewedPlayer == ePlayer) return;
    m_eViewedPlayer = ePlayer;
    clear();
}

// Linux XP2 RVA 0x2755fe0
void OccurrenceStringList::SetViewingPlayer(GameCore::PlayerTypes ePlayer) {
    if (m_eViewingPlayer == ePlayer) return;
    m_eViewingPlayer = ePlayer;
    clear();
}

constexpr auto SOURCE_FILE = C6_SRC_XP2_CACHE("Cache_Game_Gossip_Manager.cpp");

// Linux XP2 RVA 0x2756000
Manager::Manager() {
    m_pkEmptyVisibility = TurnVisibilityRef(
        new (Platform::GetMemBlockType(), SOURCE_FILE, 47, 0x33, 0) GameCore::Game::Gossip::TurnVisibility);
}

// Linux XP2 RVA 0x2756130
void Manager::Initialize(const GameCore::Game::Gossip::Manager* pkParent) {
    m_pkParent = pkParent;
    Update(pkParent, C6_CACHE_FULL, false);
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

Manager::~Manager() = default;
}

namespace GameCore::Cache::Game::Gossip {

// Linux XP2 RVA 0x2756690
GameCore::Cache::Game::Gossip::OccurrenceStringList & Manager::GetVisibleGossipStrings(GameCore::PlayerTypes eViewingPlayer, GameCore::PlayerTypes eViewedPlayer) {
    m_kCachedStrings.SetViewingPlayer(eViewingPlayer);
    m_kCachedStrings.SetViewedPlayer(eViewedPlayer);
    PopulateVisibileGossipStringList(m_kCachedStrings);
    return m_kCachedStrings;
}

} // namespace GameCore::Cache::Game::Gossip

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "EASTL/list.h"
namespace GameCore::Cache::Game::Gossip {

TurnVisibilityRef Manager::GetVisibilityForTurn(int turn, PlayerTypes viewer, PlayerTypes viewed) const {
    if (viewer != viewed && viewer != PlayerTypes::NO_PLAYER && viewed != PlayerTypes::NO_PLAYER) {
        for (auto it = m_turnVisibilities.rbegin(); it != m_turnVisibilities.rend(); ++it) {
            const auto& record = *it;
            if (record->GetTurn() <= turn && record->GetViewingPlayer() == viewer &&
                record->GetViewedPlayer() == viewed) return record;
        }
    }
    return m_pkEmptyVisibility;
}

void Manager::GetVisibleGossip(PlayerTypes viewer, PlayerTypes viewed, VisibleOccurrencList& result) {
    const auto& definitions = Definitions::GetGossipDefinitions();
    for (auto it = m_gossipItems.rbegin(); it != m_gossipItems.rend(); ++it) {
        const auto& item = *it;
        if (viewed != PlayerTypes::NO_PLAYER && item->m_eViewedPlayer != viewed) continue;
        auto visibility = GetVisibilityForTurn(item->m_iGameTurn, viewer, item->m_eViewedPlayer);
        auto* definition = definitions.Find(static_cast<unsigned>(item->m_eType));
        if (definition && visibility->GetVisibility() >= definition->GetVisibilityLevel()) {
            VisibleOccurrencEntry entry;
            entry.m_pkOccurrence = item;
            entry.m_pkVisibility = visibility;
            result.push_back(entry);
        }
    }
}

VisibleOccurrencEntry::VisibleOccurrencEntry() = default;

void Manager::PopulateVisibileGossipStringList(OccurrenceStringList& strings) {
    if (strings.GetViewingPlayer() == PlayerTypes::NO_PLAYER) return;
    VisibleOccurrencList visible;
    GetVisibleGossip(strings.GetViewingPlayer(), strings.GetViewedPlayer(), visible);
    if (visible.size() <= strings.size()) return;
    auto count = visible.size() - strings.size();
    auto position = strings.begin();
    for (auto it = visible.begin(); count && it != visible.end(); --count, ++it) {
        Localization::String message;
        const auto& item = it->m_pkOccurrence;
        if (!m_pkParent->FormatGossip(message, item, *it->m_pkVisibility)) continue;
        position = strings.insert(position, OccurenceString());
        position->m_String = message;
        position->m_uiTurn = item->m_iGameTurn;
        position->m_eOtherPlayer = item->m_eViewedPlayer;
        position->m_eType = item->m_eType;
        ++position;
    }
}

} // namespace GameCore::Cache::Game::Gossip
#endif

#ifdef _MSC_VER

namespace GameCore::Cache::Game::Gossip {

PlayerTypes OccurrenceStringList::GetViewedPlayer() const { return m_eViewedPlayer; }
PlayerTypes OccurrenceStringList::GetViewingPlayer() const { return m_eViewingPlayer; }

} // namespace GameCore::Cache::Game::Gossip
#endif

namespace GameCore::Cache::Game::Gossip {

// Linux XP2 RVA 0x2755fc0
OccurrenceStringList::OccurrenceStringList()
    : m_eViewingPlayer(static_cast<PlayerTypes>(-1)), m_eViewedPlayer(static_cast<PlayerTypes>(-1)) {}

} // namespace GameCore::Cache::Game::Gossip
