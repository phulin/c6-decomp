#include "GameCore/Cache/Game/Gossip/OccurenceString.hpp"
#include "GameCore/Cache/Game/Gossip/Manager.hpp"

namespace GameCore::Cache::Game::Gossip {

// Linux XP2 RVA 0x27562e0
void Manager::Uninitialize() {
    m_gossipItems.clear();
    m_turnVisibilities.clear();
    m_kCachedStrings.clear();
}

} // namespace GameCore::Cache::Game::Gossip
