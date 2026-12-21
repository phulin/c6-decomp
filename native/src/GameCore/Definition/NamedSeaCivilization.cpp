#include "String/BasicT.inl"
#include "GameCore/Definition/NamedSeaCivilization.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NamedSea.hpp"

// Linux XP2 RVA 0x2240b80
void GameCore::Definition::NamedSeaCivilization::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x229a4d0
int32 GameCore::Definition::NamedSeaCivilization::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22ece50
void GameCore::Definition::NamedSeaCivilization::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204410
void NamedSeaCivilization::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
    } else {
        m_CivilizationType.Empty();
    }
}

// Linux XP2 RVA 0x2204430
void NamedSeaCivilization::SetNamedSeaType(const char * namedSeaType) {
    if (namedSeaType) {
        m_NamedSeaType = namedSeaType;
    } else {
        m_NamedSeaType.Empty();
    }
}

// Linux XP2 RVA 0x229a540
void NamedSeaCivilization::SetNamedSeaReference(const GameCore::Definition::NamedSea * namedSeaReference) { m_NamedSeaReference = namedSeaReference; }

// Linux XP2 RVA 0x231d2c0
void NamedSeaCivilization::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2df2f50
const char * NamedSeaCivilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }

// Linux XP2 RVA 0x2df2f60
const GameCore::Definition::NamedSea * NamedSeaCivilization::GetNamedSeaReference() const { return m_NamedSeaReference; }

// Linux XP2 RVA 0x2240b20
NamedSeaCivilization::NamedSeaCivilization() = default;

// Linux XP2 RVA 0x227e5f0
// Linux XP2 RVA 0x227e620
NamedSeaCivilization::~NamedSeaCivilization() = default;

} // namespace GameCore::Definition
