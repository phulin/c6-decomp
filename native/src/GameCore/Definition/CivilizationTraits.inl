#pragma once

#include "GameCore/Definition/Civilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2425a00
inline const TraitReferenceCollection & Civilization::GetTraitCollection() const {
    return m_TraitCollection;
}

} // namespace GameCore::Definition
