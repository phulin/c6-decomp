#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x21d5900
inline int GlobalParameters::STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_ANYWHERE() const {
    return m_STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_ANYWHERE;
}

// Linux XP2 RVA 0x21d5980
inline int GlobalParameters::CITY_POPULATION_AQUEDUCT_BOOST() const {
    return m_CITY_POPULATION_AQUEDUCT_BOOST;
}

} // namespace GameCore::Game
