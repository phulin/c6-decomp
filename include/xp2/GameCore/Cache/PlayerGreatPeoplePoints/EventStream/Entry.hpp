#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::PlayerGreatPeoplePoints::EventStream {

class Entry {
public:
    // XP2 declaration 0x27db8e0
    Entry();
    // XP2 declaration 0x27dc2e0
    ~Entry();
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    xp2::Type<"GameCore::PlayerGreatPeoplePoints::Reflection::Variants1"> m_kVariants;  // 0x8
};

} // namespace xp2::GameCore::Cache::PlayerGreatPeoplePoints::EventStream
