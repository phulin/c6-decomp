#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::CityCitizens::EventStream {

class Entry {
public:
    // XP2 declaration 0x2711100
    Entry();
    // XP2 declaration 0x2711ac0
    ~Entry();
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    unsigned int m_id;  // 0x4
    xp2::Type<"GameCore::Cache::City::Citizens::Values"> m_kValues;  // 0x8
};

} // namespace xp2::GameCore::Cache::CityCitizens::EventStream
