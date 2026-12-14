#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::GameEras::EventStream {

class Entry {
public:
    // XP2 declaration 0x274dca0
    Entry();
    // XP2 declaration 0x274e660
    ~Entry();
private:
    xp2::Type<"GameCore::Cache::Game::Eras::Values"> m_kValues;  // 0x0
};

} // namespace xp2::GameCore::Cache::GameEras::EventStream
