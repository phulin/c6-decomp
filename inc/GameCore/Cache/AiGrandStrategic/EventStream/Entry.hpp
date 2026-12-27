#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/AI/GrandStrategic.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Cache::AiGrandStrategic::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Cache::AI::GrandStrategic::Values m_kValues;
};

} // namespace GameCore::Cache::AiGrandStrategic::EventStream
