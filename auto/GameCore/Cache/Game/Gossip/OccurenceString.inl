#pragma once
#include "GameCore/Cache/Game/Gossip/OccurenceString.hpp"
namespace GameCore::Cache::Game::Gossip {
inline uint OccurenceString::GetTurn() const { return m_uiTurn; }
}
namespace GameCore::Cache::Game::Gossip {
inline Localization::String & OccurenceString::GetShort() { return m_String; }
}
namespace GameCore::Cache::Game::Gossip {
inline int32 OccurenceString::GetType() { return static_cast<int32_t>(m_eType); }
}
