#pragma once
#include "GameCore/Cache/Map/EventStream/PlotPropertiesEntry.hpp"
namespace GameCore::Cache::Map::EventStream {
inline PlotPropertiesEntry::~PlotPropertiesEntry() { Clear(); }
}
namespace GameCore::Cache::Map::EventStream {
inline PlotPropertiesEntry::PlotPropertiesEntry() : m_pkProperties(nullptr) {}
}
namespace GameCore::Cache::Map::EventStream {
inline PlotPropertiesEntry::PlotPropertiesEntry(const PlotPropertiesEntry& rhs)
    : m_eCommand(rhs.m_eCommand), m_uiPlotIndex(rhs.m_uiPlotIndex), m_hKey(rhs.m_hKey), m_pkProperties(nullptr) {}
}
namespace GameCore::Cache::Map::EventStream {
inline PlotPropertiesEntry::PlotPropertiesEntry(PlotPropertiesEntry&& rhs)
    : m_eCommand(rhs.m_eCommand), m_uiPlotIndex(rhs.m_uiPlotIndex), m_hKey(rhs.m_hKey),
      m_pkProperties(rhs.m_pkProperties) {
    rhs.m_pkProperties = nullptr;
}
}
namespace GameCore::Cache::Map::EventStream {
inline void PlotPropertiesEntry::Clear() {
    delete m_pkProperties;
    m_pkProperties = nullptr;
}
}
