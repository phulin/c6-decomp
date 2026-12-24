#pragma once

#include "GameCore/Definition/NamedLake.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2df2cf0
inline uint32 NamedLake::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2df2d70
inline const CivilizationReferenceCollection & NamedLake::GetLakeCivilizations() const {
    return m_LakeCivilizations;
}

} // namespace GameCore::Definition
