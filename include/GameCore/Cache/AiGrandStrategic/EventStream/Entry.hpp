#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Cache/AI/GrandStrategic.hpp"

namespace GameCore::Cache::AiGrandStrategic::EventStream {

// Implicit special members.
// Linux XP2 RVA 0x2707460 0x2707e20
class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    GameCore::Cache::AI::GrandStrategic::Values m_kValues;  // 0x8
};

} // namespace GameCore::Cache::AiGrandStrategic::EventStream
