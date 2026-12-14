#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/City/BuildQueue.hpp"

namespace GameCore::Cache::CityBuildQueue::EventStream {

class Entry {
public:
    // XP2 declaration 0x270cb10
    Entry();
    // XP2 declaration 0x270d4d0
    ~Entry();
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    unsigned int m_id;  // 0x4
    GameCore::Cache::City::BuildQueue::Values m_kValues;  // 0x8
};

} // namespace GameCore::Cache::CityBuildQueue::EventStream
