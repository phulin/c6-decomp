#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedMountainCivilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedMountain.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::NamedMountainCivilization::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::NamedMountainCivilization::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::NamedMountainCivilization::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void NamedMountainCivilization::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
    } else {
        m_CivilizationType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedMountainCivilization::SetNamedMountainType(const char * namedMountainType) {
    if (namedMountainType) {
        m_NamedMountainType = namedMountainType;
    } else {
        m_NamedMountainType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedMountainCivilization::SetNamedMountainReference(const GameCore::Definition::NamedMountain * namedMountainReference) { m_NamedMountainReference = namedMountainReference; }
}
namespace GameCore::Definition {
inline void NamedMountainCivilization::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * NamedMountainCivilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }
}
namespace GameCore::Definition {
}
