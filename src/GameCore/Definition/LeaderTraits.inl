#pragma once

#include "GameCore/Definition/Leader.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2425a40
inline const TraitReferenceCollection & Leader::GetTraitCollection() const {
    return m_TraitCollection;
}

} // namespace GameCore::Definition
