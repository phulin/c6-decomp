#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/AI/CityBuild.hpp"
#include "GameCore/Cache/AI/GrandStrategic.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Cache::PlayerAi::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Cache::AI::GrandStrategic::Values m_kStrategicValues;
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > m_kCityIds;
    ::Types::Vector<GameCore::Cache::AI::CityBuild::Values, ::Types::LinearAlloc::Default<1, 0> > m_kCityValues;
};

} // namespace GameCore::Cache::PlayerAi::EventStream
