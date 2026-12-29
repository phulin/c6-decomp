#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
namespace GameCore::Cache::Emergency {
inline void Manager::Uninitialize() {}
}
namespace GameCore::Cache::Emergency {
inline const Manager::Values & Manager::GetCacheValues() const { return m_kValues; }
}
