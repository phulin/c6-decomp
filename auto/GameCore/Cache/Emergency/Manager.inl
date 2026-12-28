#pragma once
#include "GameCore/Cache/Emergency/Manager.hpp"
#include "GameCore/Emergency/Manager.hpp"
namespace GameCore::Cache::Emergency {
inline void Manager::Uninitialize() {}
}
namespace GameCore::Cache::Emergency {
inline const Manager::Values & Manager::GetCacheValues() const { return m_kValues; }
}
