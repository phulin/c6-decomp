#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Map/EventStream/Command.hpp"
#include "GameCore/Cache/Map/EventStream/PlotAppealEntryValue.hpp"
#include "uint.hpp"

namespace GameCore::Cache::Map::EventStream {

class PlotAppealEntry {
public:
    GameCore::Cache::Map::EventStream::Command m_eCommand;
    uint m_uiPlotIndex;
    GameCore::Cache::Map::EventStream::PlotAppealEntryValue m_kAppeal;
};

} // namespace GameCore::Cache::Map::EventStream
