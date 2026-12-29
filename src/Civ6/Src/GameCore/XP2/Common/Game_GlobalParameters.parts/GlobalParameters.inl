#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x20dec00
inline float GlobalParameters::COMBAT_POWER_SCALING() const {
    return m_COMBAT_POWER_SCALING;
}

// Linux XP2 RVA 0x2da8aa0
inline int GlobalParameters::COMBAT_HEAL_RELIGIOUS_CHARGE() const {
    return m_COMBAT_HEAL_RELIGIOUS_CHARGE;
}

// Linux XP2 RVA 0x203b5c0
inline int GlobalParameters::FAVOR_COST_FOR_EMERGENCY() const {
    return m_FAVOR_COST_FOR_EMERGENCY;
}

// Linux XP2 RVA 0x263cf20
inline int GlobalParameters::BARBARIAN_CLANS_UNIQUE_UNIT_CLAIM_INTERVAL_STANDARD() const {
    return m_BARBARIAN_CLANS_UNIQUE_UNIT_CLAIM_INTERVAL_STANDARD;
}

// Linux XP2 RVA 0x20b3db0
inline int GlobalParameters::ESPIONAGE_FABRICATE_SCANDAL_BASE_ENVOYS_REMOVED() const {
    return m_ESPIONAGE_FABRICATE_SCANDAL_BASE_ENVOYS_REMOVED;
}

// Linux XP2 RVA 0x2dbcc70
inline int GlobalParameters::ESPIONAGE_FABRICATE_SCANDAL_LEVEL_ENVOYS_REMOVED() const {
    return m_ESPIONAGE_FABRICATE_SCANDAL_LEVEL_ENVOYS_REMOVED;
}

// Linux XP2 RVA 0x21c1170
inline int GlobalParameters::COMBAT_MAX_HIT_POINTS() const {
    return m_COMBAT_MAX_HIT_POINTS;
}

// Linux XP2 RVA 0x2d027c0
inline int GlobalParameters::LAKE_MAX_AREA_SIZE() const {
    return m_LAKE_MAX_AREA_SIZE;
}

} // namespace GameCore::Game
