#include "String/BasicT.inl"
#include "GameCore/Definition/NamedVolcanoCivilization.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NamedVolcano.hpp"

// Linux XP2 RVA 0x2240ea0
void GameCore::Definition::NamedVolcanoCivilization::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x229a5e0
int32 GameCore::Definition::NamedVolcanoCivilization::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22ed980
void GameCore::Definition::NamedVolcanoCivilization::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204660
void NamedVolcanoCivilization::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
    } else {
        m_CivilizationType.Empty();
    }
}

// Linux XP2 RVA 0x2204680
void NamedVolcanoCivilization::SetNamedVolcanoType(const char * namedVolcanoType) {
    if (namedVolcanoType) {
        m_NamedVolcanoType = namedVolcanoType;
    } else {
        m_NamedVolcanoType.Empty();
    }
}

// Linux XP2 RVA 0x229a650
void NamedVolcanoCivilization::SetNamedVolcanoReference(const GameCore::Definition::NamedVolcano * namedVolcanoReference) { m_NamedVolcanoReference = namedVolcanoReference; }

// Linux XP2 RVA 0x231d310
void NamedVolcanoCivilization::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2dd9650
const char * NamedVolcanoCivilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }

// Linux XP2 RVA 0x2dd9660
const GameCore::Definition::NamedVolcano * NamedVolcanoCivilization::GetNamedVolcanoReference() const { return m_NamedVolcanoReference; }

// Linux XP2 RVA 0x2240e40
NamedVolcanoCivilization::NamedVolcanoCivilization() = default;

// Linux XP2 RVA 0x227e6a0
// Linux XP2 RVA 0x227e6d0
NamedVolcanoCivilization::~NamedVolcanoCivilization() = default;

} // namespace GameCore::Definition
