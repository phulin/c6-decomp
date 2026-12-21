#include "String/BasicT.inl"
#include "GameCore/Definition/NamedMountainCivilization.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NamedMountain.hpp"

// Linux XP2 RVA 0x2240220
void GameCore::Definition::NamedMountainCivilization::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x229a1a0
int32 GameCore::Definition::NamedMountainCivilization::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22eacc0
void GameCore::Definition::NamedMountainCivilization::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203d20
void NamedMountainCivilization::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
    } else {
        m_CivilizationType.Empty();
    }
}

// Linux XP2 RVA 0x2203d40
void NamedMountainCivilization::SetNamedMountainType(const char * namedMountainType) {
    if (namedMountainType) {
        m_NamedMountainType = namedMountainType;
    } else {
        m_NamedMountainType.Empty();
    }
}

// Linux XP2 RVA 0x229a210
void NamedMountainCivilization::SetNamedMountainReference(const GameCore::Definition::NamedMountain * namedMountainReference) { m_NamedMountainReference = namedMountainReference; }

// Linux XP2 RVA 0x231d1d0
void NamedMountainCivilization::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2df2ba0
const char * NamedMountainCivilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }

// Linux XP2 RVA 0x2df2bb0
const GameCore::Definition::NamedMountain * NamedMountainCivilization::GetNamedMountainReference() const { return m_NamedMountainReference; }

// Linux XP2 RVA 0x22401c0
NamedMountainCivilization::NamedMountainCivilization() = default;

// Linux XP2 RVA 0x227e3e0
// Linux XP2 RVA 0x227e410
NamedMountainCivilization::~NamedMountainCivilization() = default;

} // namespace GameCore::Definition
