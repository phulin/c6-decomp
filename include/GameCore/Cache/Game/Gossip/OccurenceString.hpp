#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"

namespace GameCore::Cache::Game::Gossip {

class OccurenceString {
public:
    OccurenceString();
    ~OccurenceString();
    OccurenceString(const GameCore::Cache::Game::Gossip::OccurenceString &);
    unsigned int GetTurn() const;
    Localization::String & GetShort();
    int32_t GetType();

    Localization::String m_String;  // 0x0
    unsigned int m_uiTurn;  // 0x80
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x84
    GameCore::GossipTypes m_eType;  // 0x88
};

} // namespace GameCore::Cache::Game::Gossip
