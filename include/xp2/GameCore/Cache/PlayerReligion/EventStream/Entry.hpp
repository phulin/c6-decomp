#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::PlayerReligion::EventStream {

class Entry {
public:
    // XP2 declaration 0x27e6ae0
    Entry();
    // XP2 declaration 0x27e74f0
    ~Entry();
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    xp2::Type<"GameCore::PlayerReligion::Reflection::Variants1"> m_kVariants;  // 0x8
    xp2::Type<"GameAttribute"> m_FaithYield;  // 0x38
};

} // namespace xp2::GameCore::Cache::PlayerReligion::EventStream
