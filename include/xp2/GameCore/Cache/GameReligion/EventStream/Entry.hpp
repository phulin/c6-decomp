#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::GameReligion::EventStream {

class Entry {
public:
    // XP2 declaration 0x2768e20
    Entry();
    // XP2 declaration 0x27697e0
    ~Entry();
private:
    xp2::Type<"GameCore::Cache::Game::Religion::Values"> m_kValues;  // 0x0
};

} // namespace xp2::GameCore::Cache::GameReligion::EventStream
