#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Game/Gossip/OccurrenceRef.hpp"
#include "GameCore/Cache/Game/Gossip/TurnVisibilityRef.hpp"
#include "GameCore/Game/Gossip/OccurrenceRef.hpp"
#include "GameCore/Game/Gossip/TurnVisibilityRef.hpp"

namespace GameCore::Cache::Game::Gossip {

struct VisibleOccurrencEntry {
    GameCore::Cache::Game::Gossip::OccurrenceRef m_pkOccurrence;
    GameCore::Cache::Game::Gossip::TurnVisibilityRef m_pkVisibility;
    VisibleOccurrencEntry();
    // XP2 declaration 0x2756e50
    VisibleOccurrencEntry(GameCore::Cache::Game::Gossip::OccurrenceRef pkOccurrence, GameCore::Cache::Game::Gossip::TurnVisibilityRef pkVisibility);
};

} // namespace GameCore::Cache::Game::Gossip
