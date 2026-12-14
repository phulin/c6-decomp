#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Map::EventStream {

class PlotPropertiesEntry {
public:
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
private:
    GameCore::Cache::Map::EventStream::Command m_eCommand;  // 0x0
    unsigned int m_uiPlotIndex;  // 0x4
    unsigned int m_hKey;  // 0x8
    xp2::Type<"Data::VariantContainer"> * m_pkProperties;  // 0x10
    bool m_bSingleVariant;  // 0x18
};

} // namespace xp2::GameCore::Cache::Map::EventStream
