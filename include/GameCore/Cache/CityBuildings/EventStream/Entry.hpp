#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/City/Buildings.hpp"

namespace GameCore::Cache::CityBuildings::EventStream {

class Entry {
public:
    // XP2 declaration 0x270f2d0
    Entry();
    // XP2 declaration 0x270fc90
    ~Entry();
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    unsigned int m_id;  // 0x4
    GameCore::Cache::City::Buildings::Values m_kValues;  // 0x8
};

} // namespace GameCore::Cache::CityBuildings::EventStream
