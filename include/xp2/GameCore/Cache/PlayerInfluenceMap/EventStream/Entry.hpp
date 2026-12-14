#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::PlayerInfluenceMap::EventStream {

class Entry {
public:
    // XP2 declaration 0x27df2c0
    Entry();
    // XP2 declaration 0x27dfc80
    ~Entry();
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    xp2::Type<"GameCore::Cache::AI::InfluenceMap::ShortArray"> m_kInfluenceMap;  // 0x8
};

} // namespace xp2::GameCore::Cache::PlayerInfluenceMap::EventStream
