#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::PlayerTreasury::EventStream {

class Entry {
public:
    // XP2 declaration 0x27f2090
    Entry();
    // XP2 declaration 0x27f2ae0
    ~Entry();
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    xp2::Type<"GameCore::PlayerTreasury::Reflection::Variants1"> m_kVariants;  // 0x4
    xp2::Type<"GameAttribute"> m_GoldYield;  // 0x20
    xp2::Type<"GameAttribute"> m_TotalMaintenance;  // 0x80
};

} // namespace xp2::GameCore::Cache::PlayerTreasury::EventStream
