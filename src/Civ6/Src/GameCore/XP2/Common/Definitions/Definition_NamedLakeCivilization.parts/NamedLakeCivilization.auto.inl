#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedLakeCivilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedLake.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::NamedLakeCivilization::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::NamedLakeCivilization::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::NamedLakeCivilization::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void NamedLakeCivilization::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
    } else {
        m_CivilizationType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedLakeCivilization::SetNamedLakeType(const char * namedLakeType) {
    if (namedLakeType) {
        m_NamedLakeType = namedLakeType;
    } else {
        m_NamedLakeType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedLakeCivilization::SetNamedLakeReference(const GameCore::Definition::NamedLake * namedLakeReference) { m_NamedLakeReference = namedLakeReference; }
}
namespace GameCore::Definition {
inline void NamedLakeCivilization::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * NamedLakeCivilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }
}
namespace GameCore::Definition {
}
