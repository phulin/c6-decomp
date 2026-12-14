#pragma once

#include "xp2/types.hpp"
#include "GameAttribute.hpp"
#include "GameCore/PlayerTreasury/Reflection/Variants1.hpp"

namespace GameCore::Cache::PlayerTreasury::EventStream {

class Entry {
public:
    Entry();
    ~Entry();

    GameCore::PlayerTypes m_ePlayer;  // 0x0
    GameCore::PlayerTreasury::Reflection::Variants1 m_kVariants;  // 0x4
    ::GameAttribute m_GoldYield;  // 0x20
    ::GameAttribute m_TotalMaintenance;  // 0x80
};

} // namespace GameCore::Cache::PlayerTreasury::EventStream
