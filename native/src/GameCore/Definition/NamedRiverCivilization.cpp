#include "String/BasicT.inl"
#include "GameCore/Definition/NamedRiverCivilization.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NamedRiver.hpp"

// Linux XP2 RVA 0x2240860
void GameCore::Definition::NamedRiverCivilization::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x229a3c0
int32 GameCore::Definition::NamedRiverCivilization::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22ec320
void GameCore::Definition::NamedRiverCivilization::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x22041c0
void NamedRiverCivilization::SetCivilizationType(const char * civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
}

// Linux XP2 RVA 0x22041e0
void NamedRiverCivilization::SetNamedRiverType(const char * namedRiverType) {
    m_NamedRiverType = namedRiverType ? namedRiverType : "";
}

// Linux XP2 RVA 0x229a430
void NamedRiverCivilization::SetNamedRiverReference(const GameCore::Definition::NamedRiver * namedRiverReference) { m_NamedRiverReference = namedRiverReference; }

// Linux XP2 RVA 0x231d270
void NamedRiverCivilization::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2dea240
const char * NamedRiverCivilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }

// Linux XP2 RVA 0x2dea250
const GameCore::Definition::NamedRiver * NamedRiverCivilization::GetNamedRiverReference() const { return m_NamedRiverReference; }

// Linux XP2 RVA 0x2240800
NamedRiverCivilization::NamedRiverCivilization() = default;

// Linux XP2 RVA 0x227e540
// Linux XP2 RVA 0x227e570
NamedRiverCivilization::~NamedRiverCivilization() = default;

} // namespace GameCore::Definition
