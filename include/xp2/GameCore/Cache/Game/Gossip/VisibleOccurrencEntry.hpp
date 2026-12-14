#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Game::Gossip {

class VisibleOccurrencEntry {
public:
    // XP2 declaration 0x2756e50
    VisibleOccurrencEntry(GameCore::Cache::Game::Gossip::OccurrenceRef pkOccurrence, GameCore::Cache::Game::Gossip::TurnVisibilityRef pkVisibility);
    // XP2 declaration 0x2756e90
    ~VisibleOccurrencEntry();
    // XP2 declaration 0x2757910
    VisibleOccurrencEntry(const GameCore::Cache::Game::Gossip::VisibleOccurrencEntry &);
private:
    GameCore::Cache::Game::Gossip::OccurrenceRef m_pkOccurrence;  // 0x0
    GameCore::Cache::Game::Gossip::TurnVisibilityRef m_pkVisibility;  // 0x10
};

} // namespace xp2::GameCore::Cache::Game::Gossip
