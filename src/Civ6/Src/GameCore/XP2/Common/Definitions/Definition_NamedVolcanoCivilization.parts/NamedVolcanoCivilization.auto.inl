#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcanoCivilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::NamedVolcanoCivilization::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::NamedVolcanoCivilization::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::NamedVolcanoCivilization::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void NamedVolcanoCivilization::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
    } else {
        m_CivilizationType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedVolcanoCivilization::SetNamedVolcanoType(const char * namedVolcanoType) {
    if (namedVolcanoType) {
        m_NamedVolcanoType = namedVolcanoType;
    } else {
        m_NamedVolcanoType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedVolcanoCivilization::SetNamedVolcanoReference(const GameCore::Definition::NamedVolcano * namedVolcanoReference) { m_NamedVolcanoReference = namedVolcanoReference; }
}
namespace GameCore::Definition {
inline void NamedVolcanoCivilization::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * NamedVolcanoCivilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }
}
namespace GameCore::Definition {
}
