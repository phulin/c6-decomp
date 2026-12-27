#pragma once
#include "GameCore/Definition/NamedOceanCivilization.hpp"
#include "GameCore/Definition/NamedOcean.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::NamedOceanCivilization::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::NamedOceanCivilization::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::NamedOceanCivilization::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void NamedOceanCivilization::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
    } else {
        m_CivilizationType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedOceanCivilization::SetNamedOceanType(const char * namedOceanType) {
    if (namedOceanType) {
        m_NamedOceanType = namedOceanType;
    } else {
        m_NamedOceanType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedOceanCivilization::SetNamedOceanReference(const GameCore::Definition::NamedOcean * namedOceanReference) { m_NamedOceanReference = namedOceanReference; }
}
namespace GameCore::Definition {
inline void NamedOceanCivilization::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * NamedOceanCivilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }
}
namespace GameCore::Definition {
inline NamedOceanCivilization::~NamedOceanCivilization() = default;
}
