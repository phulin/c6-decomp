#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"

namespace GameCore::Configuration::Game {

// Linux XP2 RVA 0x28e8a80
inline const GameCore::Configuration::Map::Instance& Instance::GetMapConfiguration() const {
    return m_kMapConfiguration;
}

} // namespace GameCore::Configuration::Game
