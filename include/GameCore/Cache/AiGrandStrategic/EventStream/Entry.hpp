#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/AI/GrandStrategic.hpp"

namespace GameCore::Cache::AiGrandStrategic::EventStream {

class Entry {
public:
    // XP2 declaration 0x2707460
    Entry();
    // XP2 declaration 0x2707e20
    ~Entry();
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    GameCore::Cache::AI::GrandStrategic::Values m_kValues;  // 0x8
};

} // namespace GameCore::Cache::AiGrandStrategic::EventStream
