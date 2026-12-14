#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::UnitExperience::EventStream {

class Entry {
public:
    // XP2 declaration 0x2802050
    Entry();
    // XP2 declaration 0x2802a10
    ~Entry();
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    unsigned int m_id;  // 0x4
    xp2::Type<"GameCore::Cache::Unit::Experience::Values"> m_kValues;  // 0x8
};

} // namespace xp2::GameCore::Cache::UnitExperience::EventStream
