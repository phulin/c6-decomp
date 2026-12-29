#pragma once
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
namespace GameCore::Cache::Game::Gossip {
inline uint OccurenceString::GetTurn() const { return m_uiTurn; }
}
namespace GameCore::Cache::Game::Gossip {
inline Localization::String & OccurenceString::GetShort() { return m_String; }
}
namespace GameCore::Cache::Game::Gossip {
inline int32 OccurenceString::GetType() { return static_cast<int32_t>(m_eType); }
}
