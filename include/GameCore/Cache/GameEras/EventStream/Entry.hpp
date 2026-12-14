#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Game/Eras.hpp"

namespace GameCore::Cache::GameEras::EventStream {

class Entry {
public:
    // XP2 declaration 0x274dca0
    Entry();
    // XP2 declaration 0x274e660
    ~Entry();
private:
    GameCore::Cache::Game::Eras::Values m_kValues;  // 0x0
};

} // namespace GameCore::Cache::GameEras::EventStream
