#pragma once

#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"

namespace GameCore::Context {

// Linux XP2 RVA 0x24264d0
inline const GameCore::Configuration::Game::Instance & Instance::GetConfiguration() {
    return m_kConfiguration;
}

} // namespace GameCore::Context
