#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2425a40
inline const TraitReferenceCollection & Leader::GetTraitCollection() const {
    return m_TraitCollection;
}

} // namespace GameCore::Definition
