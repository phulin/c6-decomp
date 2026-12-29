#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fcca50
inline const BoostReferenceCollection & Technology::GetBoostCollectionReference() const {
    return m_BoostCollectionReference;
}

// Linux XP2 RVA 0x20de450
inline const Era * Technology::GetEraReference() const {
    return m_EraReference;
}

} // namespace GameCore::Definition
