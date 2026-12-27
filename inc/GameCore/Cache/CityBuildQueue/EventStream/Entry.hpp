#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/City/BuildQueue.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::Cache::CityBuildQueue::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    uint m_id;
    GameCore::Cache::City::BuildQueue::Values m_kValues;
};

} // namespace GameCore::Cache::CityBuildQueue::EventStream
