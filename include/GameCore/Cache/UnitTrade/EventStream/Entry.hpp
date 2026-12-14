#pragma once

#include "xp2/types.hpp"
#include "GameCore/UnitTrade/Reflection/Variants1.hpp"

namespace GameCore::Cache::UnitTrade::EventStream {

// Linux XP2 RVA 0x280a600 (implicit default constructor)
class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    int m_id;  // 0x4
    GameCore::UnitTrade::Reflection::Variants1 m_kVariants;  // 0x8
};

} // namespace GameCore::Cache::UnitTrade::EventStream
