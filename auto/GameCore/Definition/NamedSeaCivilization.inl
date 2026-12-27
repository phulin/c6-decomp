#pragma once
#include "GameCore/Definition/NamedSeaCivilization.hpp"
#include "GameCore/Definition/NamedSea.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::NamedSeaCivilization::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::NamedSeaCivilization::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::NamedSeaCivilization::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void NamedSeaCivilization::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
    } else {
        m_CivilizationType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedSeaCivilization::SetNamedSeaType(const char * namedSeaType) {
    if (namedSeaType) {
        m_NamedSeaType = namedSeaType;
    } else {
        m_NamedSeaType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedSeaCivilization::SetNamedSeaReference(const GameCore::Definition::NamedSea * namedSeaReference) { m_NamedSeaReference = namedSeaReference; }
}
namespace GameCore::Definition {
inline void NamedSeaCivilization::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * NamedSeaCivilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }
}
namespace GameCore::Definition {
inline NamedSeaCivilization::~NamedSeaCivilization() = default;
}
