#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesertCivilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesert.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::NamedDesertCivilization::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::NamedDesertCivilization::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::NamedDesertCivilization::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void NamedDesertCivilization::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
    } else {
        m_CivilizationType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedDesertCivilization::SetNamedDesertType(const char * namedDesertType) {
    if (namedDesertType) {
        m_NamedDesertType = namedDesertType;
    } else {
        m_NamedDesertType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedDesertCivilization::SetNamedDesertReference(const GameCore::Definition::NamedDesert * namedDesertReference) { m_NamedDesertReference = namedDesertReference; }
}
namespace GameCore::Definition {
inline void NamedDesertCivilization::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * NamedDesertCivilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }
}
namespace GameCore::Definition {
}
