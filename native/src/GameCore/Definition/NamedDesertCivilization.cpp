#include "String/BasicT.inl"
#include "GameCore/Definition/NamedDesertCivilization.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NamedDesert.hpp"

// Linux XP2 RVA 0x223fbe0
void GameCore::Definition::NamedDesertCivilization::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2299f80
int32 GameCore::Definition::NamedDesertCivilization::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22e9660
void GameCore::Definition::NamedDesertCivilization::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203880
void NamedDesertCivilization::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
    } else {
        m_CivilizationType.Empty();
    }
}

// Linux XP2 RVA 0x22038a0
void NamedDesertCivilization::SetNamedDesertType(const char * namedDesertType) {
    if (namedDesertType) {
        m_NamedDesertType = namedDesertType;
    } else {
        m_NamedDesertType.Empty();
    }
}

// Linux XP2 RVA 0x2299ff0
void NamedDesertCivilization::SetNamedDesertReference(const GameCore::Definition::NamedDesert * namedDesertReference) { m_NamedDesertReference = namedDesertReference; }

// Linux XP2 RVA 0x231d130
void NamedDesertCivilization::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2df2a70
const char * NamedDesertCivilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }

// Linux XP2 RVA 0x2df2a80
const GameCore::Definition::NamedDesert * NamedDesertCivilization::GetNamedDesertReference() const { return m_NamedDesertReference; }

// Linux XP2 RVA 0x223fb80
NamedDesertCivilization::NamedDesertCivilization() = default;

// Linux XP2 RVA 0x227e280
// Linux XP2 RVA 0x227e2b0
NamedDesertCivilization::~NamedDesertCivilization() = default;

} // namespace GameCore::Definition
