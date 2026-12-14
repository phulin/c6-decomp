#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Game/Eras.hpp"

namespace GameCore::Cache::GameEras::EventStream {

// Linux XP2 RVA 0x274dca0 (implicit default constructor)
// Linux XP2 RVA 0x274e660 (implicit destructor)
class Entry {
public:
    GameCore::Cache::Game::Eras::Values m_kValues;  // 0x0
};

} // namespace GameCore::Cache::GameEras::EventStream
