#pragma once

#include "GameCore/Definition/Civic.hpp"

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
