#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fccd10
inline uint32 Improvement::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x21d5f40
inline const Improvement_ValidResourceReferenceCollection & Improvement::GetValidResources() const {
    return m_ValidResources;
}

} // namespace GameCore::Definition
