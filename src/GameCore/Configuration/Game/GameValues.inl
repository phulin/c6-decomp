#pragma once

#include "GameCore/Configuration/Game/Instance.hpp"

namespace GameCore::Configuration::Game {

// Linux XP2 RVA 0x28e8990
inline const Instance::MapType& Instance::GetGameValues() const {
    return *m_pkGameVariants;
}

} // namespace GameCore::Configuration::Game
