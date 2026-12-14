#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Game::Gossip {

// Native base: public eastl::list<GameCore::Cache::Game::Gossip::OccurenceString, eastl::allocator>
class OccurrenceStringList {
public:
    // XP2 declaration 0x2755fc0
    OccurrenceStringList();
    // XP2 declaration 0x2755fe0
    void SetViewingPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2755ff0
    void SetViewedPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2756ff0
    GameCore::PlayerTypes GetViewingPlayer() const;
    // XP2 declaration 0x2757010
    GameCore::PlayerTypes GetViewedPlayer() const;
private:
    GameCore::PlayerTypes m_eViewingPlayer;  // 0x14
    GameCore::PlayerTypes m_eViewedPlayer;  // 0x18
};

} // namespace xp2::GameCore::Cache::Game::Gossip
