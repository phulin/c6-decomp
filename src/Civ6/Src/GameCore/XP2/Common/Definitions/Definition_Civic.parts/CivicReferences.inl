#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fcc9f0
inline const BoostReferenceCollection & Civic::GetBoostCollectionRef() const {
    return m_BoostCollectionRef;
}

// Linux XP2 RVA 0x20de400
inline const Era * Civic::GetEraReference() const {
    return m_EraReference;
}

} // namespace GameCore::Definition
