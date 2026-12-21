#include "String/BasicT.inl"
#include "GameCore/Definition/NamedOceanCivilization.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NamedOcean.hpp"

// Linux XP2 RVA 0x2240540
void GameCore::Definition::NamedOceanCivilization::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x229a2b0
int32 GameCore::Definition::NamedOceanCivilization::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22eb7f0
void GameCore::Definition::NamedOceanCivilization::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203f70
void NamedOceanCivilization::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
    } else {
        m_CivilizationType.Empty();
    }
}

// Linux XP2 RVA 0x2203f90
void NamedOceanCivilization::SetNamedOceanType(const char * namedOceanType) {
    if (namedOceanType) {
        m_NamedOceanType = namedOceanType;
    } else {
        m_NamedOceanType.Empty();
    }
}

// Linux XP2 RVA 0x229a320
void NamedOceanCivilization::SetNamedOceanReference(const GameCore::Definition::NamedOcean * namedOceanReference) { m_NamedOceanReference = namedOceanReference; }

// Linux XP2 RVA 0x231d220
void NamedOceanCivilization::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2df2e10
const char * NamedOceanCivilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }

// Linux XP2 RVA 0x2df2e20
const GameCore::Definition::NamedOcean * NamedOceanCivilization::GetNamedOceanReference() const { return m_NamedOceanReference; }

// Linux XP2 RVA 0x22404e0
NamedOceanCivilization::NamedOceanCivilization() = default;

// Linux XP2 RVA 0x227e490
// Linux XP2 RVA 0x227e4c0
NamedOceanCivilization::~NamedOceanCivilization() = default;

} // namespace GameCore::Definition
