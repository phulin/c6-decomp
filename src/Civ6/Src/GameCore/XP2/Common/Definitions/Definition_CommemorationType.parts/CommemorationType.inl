#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2112850
inline uint32 CommemorationType::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x299de80
inline const GameCore::Definition::Era * CommemorationType::GetMinimumGameEraReference() const { return m_MinimumGameEraReference; }

// Linux XP2 RVA 0x299de90
inline const GameCore::Definition::Era * CommemorationType::GetMaximumGameEraReference() const { return m_MaximumGameEraReference; }

} // namespace GameCore::Definition
