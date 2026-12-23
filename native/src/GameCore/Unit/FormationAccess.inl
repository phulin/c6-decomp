#pragma once

#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x20214e0
inline const Formation::Instance* Instance::GetFormation() const {
    return m_pkFormation;
}

} // namespace GameCore::Unit
