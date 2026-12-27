#pragma once
#include "GameCore/Cache/Game/Gossip/OccurrenceStringList.hpp"
#include "EASTL/list.h"
#include "GameCore/Cache/Game/Gossip/OccurenceString.hpp"
namespace GameCore::Cache::Game::Gossip {
inline OccurrenceStringList::OccurrenceStringList()
    : m_eViewingPlayer(static_cast<PlayerTypes>(-1)), m_eViewedPlayer(static_cast<PlayerTypes>(-1)) {}
}
