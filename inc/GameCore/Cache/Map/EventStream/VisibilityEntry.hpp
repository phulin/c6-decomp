#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Map/EventStream/Command.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/VisibilityLayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::Cache::Map::EventStream {

class VisibilityEntry {
public:
    GameCore::Cache::Map::EventStream::Command m_eCommand;
    GameCore::PlayerTypes m_ePlayer;
    uint m_uiPlotIndex;
    GameCore::VisibilityLayerTypes m_eLayerType;
    int m_iLayerValue;
    bool m_bRevealed;
};

} // namespace GameCore::Cache::Map::EventStream
