#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::PlayerAi::EventStream {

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
    xp2::Type<"GameCore::Cache::AI::GrandStrategic::Values"> m_kStrategicValues;  // 0x8
    xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> m_kCityIds;  // 0x98
    xp2::Type<"Types::Vector<GameCore::Cache::AI::CityBuild::Values, Types::LinearAlloc::Default<1, 0> >"> m_kCityValues;  // 0xb0
};

} // namespace xp2::GameCore::Cache::PlayerAi::EventStream
