#pragma once

#include "Libraries.hpp"

#include "GameCore/GossipTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Localization/String.hpp"
#include "int32.hpp"
#include "uint.hpp"

namespace GameCore::Cache::Game::Gossip {

struct OccurenceString {
    Localization::String m_String;
    uint m_uiTurn;
    GameCore::PlayerTypes m_eOtherPlayer;
    GameCore::GossipTypes m_eType;
    // XP2 declaration 0x278efb0
    Localization::String & GetShort();
    Localization::String & GetLong();
    // XP2 declaration 0x278efc0
    int32 GetType();
    // XP2 declaration 0x278efa0
    uint GetTurn() const;
    GameCore::PlayerTypes GetOtherPlayerID() const;
    OccurenceString();
};

} // namespace GameCore::Cache::Game::Gossip

namespace GameCore::Cache::Game::Gossip {

// Linux XP2 RVA 0x2757170
[[gnu::used]] inline OccurenceString::OccurenceString() = default;

} // namespace GameCore::Cache::Game::Gossip
