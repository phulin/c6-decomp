#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Game/NationalParks.hpp"

namespace GameCore::Cache::GameNationalParks::EventStream {

class Entry {
public:
    // XP2 declaration 0x2765c30
    Entry();
    // XP2 declaration 0x27665f0
    ~Entry();
private:
    GameCore::Cache::Game::NationalParks::Values m_kValues;  // 0x0
};

} // namespace GameCore::Cache::GameNationalParks::EventStream
