#pragma once

#include "Libraries.hpp"

namespace Data { class VariantContainer; }

#include "GameCore/Cache/Map/EventStream/Command.hpp"
#include "uint.hpp"

namespace GameCore::Cache::Map::EventStream {

class PlotPropertiesEntry {
public:
    GameCore::Cache::Map::EventStream::Command m_eCommand;
    uint m_uiPlotIndex;
    uint m_hKey;
    ::Data::VariantContainer * m_pkProperties;
    bool m_bSingleVariant;
    // XP2 declaration 0x27bbd40
    PlotPropertiesEntry();
    // XP2 declaration 0x27bbd50
    PlotPropertiesEntry(const GameCore::Cache::Map::EventStream::PlotPropertiesEntry & rhs);
    // XP2 declaration 0x27bbd70
    PlotPropertiesEntry(GameCore::Cache::Map::EventStream::PlotPropertiesEntry && rhs);
    // XP2 declaration 0x27bbda0
    ~PlotPropertiesEntry();
    // XP2 declaration 0x27bbdb0
    void Clear();
};

} // namespace GameCore::Cache::Map::EventStream
