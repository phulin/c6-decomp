#pragma once
#include "GameCore/YieldMonitor/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
namespace GameCore::YieldMonitor {
}
namespace GameCore::YieldMonitor {
}
namespace GameCore::YieldMonitor {
inline void Instance::Uninitialize() {
    m_PlotYields.clear();
    m_PlotYields.shrink_to_fit();
}
}
