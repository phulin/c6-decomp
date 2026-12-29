#pragma once
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "EASTL/list.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
namespace GameCore::Cache::Game::Gossip {
inline OccurrenceStringList::OccurrenceStringList()
    : m_eViewingPlayer(static_cast<PlayerTypes>(-1)), m_eViewedPlayer(static_cast<PlayerTypes>(-1)) {}
}
