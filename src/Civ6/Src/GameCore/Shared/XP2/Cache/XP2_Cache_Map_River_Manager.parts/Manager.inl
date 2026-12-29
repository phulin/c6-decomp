#pragma once

#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_River_Manager.h"

namespace GameCore::Cache::Map::River {

// Linux XP2 RVA 0x2c8bce0
inline const RiverDataModel& Manager::GetRiverModel() const { return m_kValues; }

} // namespace GameCore::Cache::Map::River
