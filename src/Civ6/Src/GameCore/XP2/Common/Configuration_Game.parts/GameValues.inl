#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"

namespace GameCore::Configuration::Game {

// Linux XP2 RVA 0x28e8990
inline const Instance::MapType& Instance::GetGameValues() const {
    return *m_pkGameVariants;
}

} // namespace GameCore::Configuration::Game
