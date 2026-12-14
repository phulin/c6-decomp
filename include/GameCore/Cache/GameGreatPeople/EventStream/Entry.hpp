#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Game/GreatPeople.hpp"

namespace GameCore::Cache::GameGreatPeople::EventStream {

class Entry {
public:
    // XP2 declaration 0x2759a00
    Entry();
    // XP2 declaration 0x275a3c0
    ~Entry();
private:
    GameCore::Cache::Game::GreatPeople::Values m_kValues;  // 0x0
};

} // namespace GameCore::Cache::GameGreatPeople::EventStream
