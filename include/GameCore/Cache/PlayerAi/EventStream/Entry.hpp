#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Cache/AI/GrandStrategic.hpp"
#include "GameCore/Cache/AI/CityBuild.hpp"
#include <vector>

namespace GameCore::Cache::PlayerAi::EventStream {

class Entry {
public:
    // XP2 declaration 0x27c6be0
    Entry();
    // XP2 declaration 0x27c6d30
    ~Entry();
    // XP2 declaration 0x27c7690
    Entry(GameCore::Cache::PlayerAi::EventStream::Entry &&);
    // XP2 declaration 0x27c8140
    Entry(const GameCore::Cache::PlayerAi::EventStream::Entry &);
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    GameCore::Cache::AI::GrandStrategic::Values m_kStrategicValues;  // 0x8
    std::vector<unsigned int> m_kCityIds;  // 0x98
    std::vector<GameCore::Cache::AI::CityBuild::Values> m_kCityValues;  // 0xb0
};

} // namespace GameCore::Cache::PlayerAi::EventStream
