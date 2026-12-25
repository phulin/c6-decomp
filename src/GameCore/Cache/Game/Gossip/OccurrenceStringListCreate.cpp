#include "EASTL/list.h"
#include "GameCore/Cache/Game/Gossip/OccurenceString.hpp"
#include "GameCore/Cache/Game/Gossip/OccurrenceStringList.hpp"

namespace GameCore::Cache::Game::Gossip {

// Linux XP2 RVA 0x2755fc0
OccurrenceStringList::OccurrenceStringList()
    : m_eViewingPlayer(static_cast<PlayerTypes>(-1)), m_eViewedPlayer(static_cast<PlayerTypes>(-1)) {}

} // namespace GameCore::Cache::Game::Gossip
