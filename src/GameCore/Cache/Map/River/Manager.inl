#pragma once

#include "GameCore/Cache/Map/River/Manager.hpp"

namespace GameCore::Cache::Map::River {

// Linux XP2 RVA 0x2c8bce0
inline const RiverDataModel& Manager::GetRiverModel() const { return m_kValues; }

} // namespace GameCore::Cache::Map::River
