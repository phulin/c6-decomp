#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::UnitAbility::EventStream {

class Entry {
public:
    // XP2 declaration 0x27fbbb0
    Entry();
    // XP2 declaration 0x27fc570
    ~Entry();
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    unsigned int m_id;  // 0x4
    xp2::Type<"GameCore::UnitAbility::Reflection::Variants1"> m_kVariants;  // 0x8
};

} // namespace xp2::GameCore::Cache::UnitAbility::EventStream
