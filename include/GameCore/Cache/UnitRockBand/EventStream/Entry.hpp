#pragma once

#include "XP2/Types.hpp"
#include "GameCore/UnitRockBand/Reflection/Variants1.hpp"

namespace GameCore::Cache::UnitRockBand::EventStream {

// Linux XP2 RVA 0x2808b30 (implicit default constructor)
class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    unsigned int m_id;  // 0x4
    GameCore::UnitRockBand::Reflection::Variants1 m_kVariants;  // 0x8
};

} // namespace GameCore::Cache::UnitRockBand::EventStream
