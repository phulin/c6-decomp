#pragma once

#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Terrain_Manager.h"

namespace GameCore::Cache::Map::Terrain {

// Linux XP2 RVA 0x2815d50
inline CoastalLowlandDataHandler& Manager::EditCoastalLowlands() { return m_kCoastalLowlandData; }

// Linux XP2 RVA 0x2817880
inline const CoastalLowlandDataModel& Manager::GetCoastalLowlands() const { return m_kCoastalLowlandData; }

// Linux XP2 RVA 0x2c8bff0
inline bool Manager::IsFlooded(int iPlotIndex) const { return GetCoastalLowlands().IsFlooded(iPlotIndex); }

// Linux XP2 RVA 0x2c8c010
inline bool Manager::IsSubmerged(int iPlotIndex) const { return GetCoastalLowlands().IsSubmerged(iPlotIndex); }

} // namespace GameCore::Cache::Map::Terrain
