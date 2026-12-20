#include "GameCore/Cache/Game/Gossip/OccurenceString.hpp"

namespace GameCore::Cache::Game::Gossip {

// Linux XP2 RVA 0x278efa0
uint OccurenceString::GetTurn() const { return m_uiTurn; }

// Linux XP2 RVA 0x278efb0
Localization::String & OccurenceString::GetShort() { return m_String; }

// Linux XP2 RVA 0x278efc0
int32 OccurenceString::GetType() { return static_cast<int32_t>(m_eType); }

} // namespace GameCore::Cache::Game::Gossip
