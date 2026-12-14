#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::PlayerStats::EventStream {

class Entry {
public:
    // XP2 declaration 0x27eae90
    Entry();
    // XP2 declaration 0x27eaf10
    ~Entry();
    // XP2 declaration 0x27eb430
    Entry(GameCore::Cache::PlayerStats::EventStream::Entry &&);
    // XP2 declaration 0x27ebaa0
    Entry(const GameCore::Cache::PlayerStats::EventStream::Entry &);
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    xp2::Type<"GameCore::PlayerStats::Reflection::Variants1"> m_kVariants;  // 0x8
};

} // namespace xp2::GameCore::Cache::PlayerStats::EventStream
