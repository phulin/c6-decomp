#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Game::Gossip {

class OccurenceString {
public:
    // XP2 declaration 0x2757170
    OccurenceString();
    // XP2 declaration 0x2757180
    ~OccurenceString();
    // XP2 declaration 0x2757b70
    OccurenceString(const GameCore::Cache::Game::Gossip::OccurenceString &);
    // XP2 declaration 0x278efa0
    unsigned int GetTurn() const;
    // XP2 declaration 0x278efb0
    // DWARF: Localization::String & GetShort();
    xp2::Type<"Localization::String"> & GetShort();
    // XP2 declaration 0x278efc0
    int32_t GetType();
private:
    xp2::Type<"Localization::String"> m_String;  // 0x0
    unsigned int m_uiTurn;  // 0x80
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x84
    GameCore::GossipTypes m_eType;  // 0x88
};

} // namespace xp2::GameCore::Cache::Game::Gossip
