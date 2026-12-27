#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/City/Buildings.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::Cache::CityBuildings::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    uint m_id;
    GameCore::Cache::City::Buildings::Values m_kValues;
};

} // namespace GameCore::Cache::CityBuildings::EventStream
