#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Cache/Game/Religion.hpp"

namespace GameCore::Cache::GameReligion::EventStream {

class Entry {
public:
    // XP2 declaration 0x2768e20
    Entry();
    // XP2 declaration 0x27697e0
    ~Entry();
private:
    GameCore::Cache::Game::Religion::Values m_kValues;  // 0x0
};

} // namespace GameCore::Cache::GameReligion::EventStream
