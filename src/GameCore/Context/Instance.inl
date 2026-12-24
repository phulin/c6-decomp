#pragma once

#include "GameCore/Context/Instance.hpp"

namespace GameCore::Context {

// Linux XP2 RVA 0x24264d0
inline const GameCore::Configuration::Game::Instance & Instance::GetConfiguration() {
    return m_kConfiguration;
}

} // namespace GameCore::Context
