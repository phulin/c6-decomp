#pragma once

#include "XP2/Types.hpp"
#include "GameCore/PlayerGreatPeoplePoints/Reflection/Variants1.hpp"

namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream {

class Entry {
public:
    Entry();
    ~Entry();

    GameCore::PlayerTypes m_ePlayer;  // 0x0
    GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 m_kVariants;  // 0x8
};

} // namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream
