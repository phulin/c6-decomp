#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20e0130
inline const CivicReferenceCollection & Era::GetCivicCollectionReference() const {
    return m_CivicCollectionReference;
}

} // namespace GameCore::Definition
