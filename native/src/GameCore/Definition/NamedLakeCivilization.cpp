#include "String/BasicT.inl"
#include "GameCore/Definition/NamedLakeCivilization.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NamedLake.hpp"

// Linux XP2 RVA 0x223ff00
void GameCore::Definition::NamedLakeCivilization::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x229a090
int32 GameCore::Definition::NamedLakeCivilization::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22ea190
void GameCore::Definition::NamedLakeCivilization::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203ad0
void NamedLakeCivilization::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
    } else {
        m_CivilizationType.Empty();
    }
}

// Linux XP2 RVA 0x2203af0
void NamedLakeCivilization::SetNamedLakeType(const char * namedLakeType) {
    if (namedLakeType) {
        m_NamedLakeType = namedLakeType;
    } else {
        m_NamedLakeType.Empty();
    }
}

// Linux XP2 RVA 0x229a100
void NamedLakeCivilization::SetNamedLakeReference(const GameCore::Definition::NamedLake * namedLakeReference) { m_NamedLakeReference = namedLakeReference; }

// Linux XP2 RVA 0x231d180
void NamedLakeCivilization::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2df2cd0
const char * NamedLakeCivilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }

// Linux XP2 RVA 0x2df2ce0
const GameCore::Definition::NamedLake * NamedLakeCivilization::GetNamedLakeReference() const { return m_NamedLakeReference; }

// Linux XP2 RVA 0x223fea0
NamedLakeCivilization::NamedLakeCivilization() = default;

// Linux XP2 RVA 0x227e330
// Linux XP2 RVA 0x227e360
NamedLakeCivilization::~NamedLakeCivilization() = default;

} // namespace GameCore::Definition
