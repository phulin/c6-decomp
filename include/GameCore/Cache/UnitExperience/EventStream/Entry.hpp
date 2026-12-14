#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Unit/Experience.hpp"

namespace GameCore::Cache::UnitExperience::EventStream {

// Linux XP2 RVA 0x2802050 (implicit default constructor)
// Linux XP2 RVA 0x2802a10 (implicit destructor)
class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    unsigned int m_id;  // 0x4
    GameCore::Cache::Unit::Experience::Values m_kValues;  // 0x8
};

} // namespace GameCore::Cache::UnitExperience::EventStream
