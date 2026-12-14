#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::UnitGreatPerson::EventStream {

class Entry {
public:
    // XP2 declaration 0x2803e60
    Entry();
    // XP2 declaration 0x2804820
    ~Entry();
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    int m_id;  // 0x4
    xp2::Type<"GameCore::UnitGreatPerson::Reflection::Variants1"> m_kVariants;  // 0x8
};

} // namespace xp2::GameCore::Cache::UnitGreatPerson::EventStream
