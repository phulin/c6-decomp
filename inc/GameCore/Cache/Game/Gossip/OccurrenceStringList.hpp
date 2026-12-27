#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Game::Gossip { struct OccurenceString; }

#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Cache::Game::Gossip {

class OccurrenceStringList : public eastl::list<GameCore::Cache::Game::Gossip::OccurenceString, eastl::allocator> {
protected:
    GameCore::PlayerTypes m_eViewingPlayer;
    GameCore::PlayerTypes m_eViewedPlayer;
public:
    // XP2 declaration 0x2755fc0
    OccurrenceStringList();
    // XP2 declaration 0x2756ff0
    GameCore::PlayerTypes GetViewingPlayer() const;
    // XP2 declaration 0x2755fe0
    void SetViewingPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2757010
    GameCore::PlayerTypes GetViewedPlayer() const;
    // XP2 declaration 0x2755ff0
    void SetViewedPlayer(GameCore::PlayerTypes ePlayer);
};

} // namespace GameCore::Cache::Game::Gossip
