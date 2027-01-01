#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include <memory>
#include "EASTL/list.h"
#include "EASTL/vector.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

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

constexpr auto SOURCE_FILE = C6_GAME_FILE(R"(XP2\Cache\Cache_Game_Gossip_Manager.cpp)", "XP2/Cache/Cache_Game_Gossip_Manager.cpp");

// Linux XP2 RVA 0x2756000
Manager::Manager() {
    m_pkEmptyVisibility = TurnVisibilityRef(
        new (Platform::GetMemBlockType(), SOURCE_FILE, 47, 0x33, 0) GameCore::Game::Gossip::TurnVisibility);
}

// Linux XP2 RVA 0x2756130
void Manager::Initialize(const GameCore::Game::Gossip::Manager* pkParent) {
    m_pkParent = pkParent;
    Update(pkParent, ::GameCore::Cache::FullCopy, false);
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

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
namespace GameCore::Cache::Game::Gossip {

// Linux XP2 RVA 0x2756310
void Manager::GetVisibleGossip(PlayerTypes eViewingPlayer, PlayerTypes eViewedPlayer, VisibleOccurrencList& kList) {
    const auto& kGossipDefs = Definitions::GetGossipDefinitions();
    for (OccurrenceList::const_reverse_iterator itr = m_gossipItems.rbegin(); itr != m_gossipItems.rend(); ++itr) {
        const OccurrenceRef& currentGossip = *itr;
        if (eViewedPlayer != PlayerTypes::NO_PLAYER) {
            if (currentGossip->m_eViewedPlayer != eViewedPlayer) continue;
        }

        TurnVisibilityRef pkVis = GetVisibilityForTurn(currentGossip->m_iGameTurn, eViewingPlayer, currentGossip->m_eViewedPlayer);
        const auto* pkDef = kGossipDefs.Find(static_cast<uint>(currentGossip->m_eType));
        if (pkDef) {
            if (pkVis->GetVisibility() >= pkDef->GetVisibilityLevel()) {
                kList.push_back(VisibleOccurrencEntry(currentGossip, pkVis));
            }
        }
    }
}

// Linux XP2 RVA 0x2756520
TurnVisibilityRef Manager::GetVisibilityForTurn(int iTurn, PlayerTypes eViewingPlayer, PlayerTypes eViewedPlayer) const {
    TurnVisibilityRef pkResult = m_pkEmptyVisibility;

    if (eViewedPlayer != PlayerTypes::NO_PLAYER && eViewingPlayer != PlayerTypes::NO_PLAYER &&
        eViewedPlayer != eViewingPlayer) {
        for (TurnVisibilityList::const_reverse_iterator itr = m_turnVisibilities.rbegin(); itr != m_turnVisibilities.rend(); ++itr) {
            if ((*itr)->GetTurn() <= iTurn &&
                (*itr)->GetViewingPlayer() == eViewingPlayer &&
                (*itr)->GetViewedPlayer() == eViewedPlayer) {
                pkResult = (*itr);
                break;
            }
        }
    }

    return pkResult;
}

// Linux XP2 RVA 0x27566d0
void Manager::PopulateVisibileGossipStringList(OccurrenceStringList& kList) {
    if (kList.GetViewingPlayer() != PlayerTypes::NO_PLAYER) {
        VisibleOccurrencList kTemp;
        GetVisibleGossip(kList.GetViewingPlayer(), kList.GetViewedPlayer(), kTemp);

        uint uiParentSize = kTemp.size();
        uint uiSize = kList.size();

        if (uiParentSize > uiSize) {
            uiParentSize -= uiSize;

            VisibleOccurrencList::const_iterator itr = kTemp.begin();
            OccurrenceStringList::iterator kInsert = kList.begin();
            while (uiParentSize-- > 0 && itr != kTemp.end()) {
                Localization::String message;
                if (m_pkParent->FormatGossip(message, itr->m_pkOccurrence, *itr->m_pkVisibility)) {
                    kInsert = kList.insert(kInsert, OccurenceString());
                    (*kInsert).m_String = message;
                    (*kInsert).m_uiTurn = itr->m_pkOccurrence->m_iGameTurn;
                    (*kInsert).m_eOtherPlayer = itr->m_pkOccurrence->m_eViewedPlayer;
                    (*kInsert).m_eType = itr->m_pkOccurrence->m_eType;
                    ++kInsert;
                }
                ++itr;
            }
        }
    }
}


// Linux XP2 RVA 0x2755fc0
OccurrenceStringList::OccurrenceStringList()
    : m_eViewingPlayer(static_cast<PlayerTypes>(-1)), m_eViewedPlayer(static_cast<PlayerTypes>(-1)) {}

} // namespace GameCore::Cache::Game::Gossip
