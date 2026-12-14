#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/City/Citizens.hpp"

namespace GameCore::Cache::CityCitizens::EventStream {

class Entry {
public:
    Entry();
    ~Entry();
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    unsigned int m_id;  // 0x4
    GameCore::Cache::City::Citizens::Values m_kValues;  // 0x8
};

} // namespace GameCore::Cache::CityCitizens::EventStream
