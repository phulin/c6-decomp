#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::UnitRockBand::EventStream {

class Entry {
public:
    // XP2 declaration 0x2808b30
    Entry();
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    unsigned int m_id;  // 0x4
    xp2::Type<"GameCore::UnitRockBand::Reflection::Variants1"> m_kVariants;  // 0x8
};

} // namespace xp2::GameCore::Cache::UnitRockBand::EventStream
