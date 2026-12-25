#include "Data/VariantContainer.hpp"
#include "GameCore/Cache/Map/EventStream/PlotPropertiesEntry.hpp"

namespace GameCore::Cache::Map::EventStream {

// Linux XP2 RVA 0x27bbd40
PlotPropertiesEntry::PlotPropertiesEntry() : m_pkProperties(nullptr) {}

// Linux XP2 RVA 0x27bbd50
PlotPropertiesEntry::PlotPropertiesEntry(const PlotPropertiesEntry& rhs)
    : m_eCommand(rhs.m_eCommand), m_uiPlotIndex(rhs.m_uiPlotIndex), m_hKey(rhs.m_hKey), m_pkProperties(nullptr) {}

// Linux XP2 RVA 0x27bbd70
PlotPropertiesEntry::PlotPropertiesEntry(PlotPropertiesEntry&& rhs)
    : m_eCommand(rhs.m_eCommand), m_uiPlotIndex(rhs.m_uiPlotIndex), m_hKey(rhs.m_hKey),
      m_pkProperties(rhs.m_pkProperties) {
    rhs.m_pkProperties = nullptr;
}

// Linux XP2 RVA 0x27bbda0
PlotPropertiesEntry::~PlotPropertiesEntry() { Clear(); }

// Linux XP2 RVA 0x27bbdb0
void PlotPropertiesEntry::Clear() {
    delete m_pkProperties;
    m_pkProperties = nullptr;
}

} // namespace GameCore::Cache::Map::EventStream
