#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/NamedDesert.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x223fa40
void GameCore::Definition::NamedDesert::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2299f20
int32 GameCore::Definition::NamedDesert::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22e8e50
void GameCore::Definition::NamedDesert::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22e9380
uint32 GameCore::Definition::NamedDesert::GetTypeHash() const {
    return m_NamedDesertTypeHash;
}

// Linux XP2 RVA 0x295d8f0
uint32 GameCore::Definition::NamedDesert::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203740
void NamedDesert::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x2203760
void NamedDesert::SetNamedDesertType(const char * namedDesertType) {
    if (namedDesertType) {
        m_NamedDesertType = namedDesertType;
        m_NamedDesertTypeHash = GameCore::Utilities::MakeHash(namedDesertType);
    } else {
        m_NamedDesertType.Empty();
        m_NamedDesertTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231d0f0
void NamedDesert::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d120
const char * NamedDesert::GetTypeName() const {
    return m_NamedDesertType.c_str();
}

// Linux XP2 RVA 0x295da60
const char * NamedDesert::GetName() const { return m_Name.c_str(); }

// Linux XP2 RVA 0x223f9d0
NamedDesert::NamedDesert() = default;

// Linux XP2 RVA 0x227e220
// Linux XP2 RVA 0x227e260
NamedDesert::~NamedDesert() = default;

// Linux XP2 RVA 0x2df2b00
const CivilizationReferenceCollection & NamedDesert::GetDesertCivilizations() const {
    return m_DesertCivilizations;
}

// Linux XP2 RVA 0x2299f40
void NamedDesert::SetDesertCivilizations(CivilizationReferenceCollection && desertCivilizations) {
    m_DesertCivilizations = std::move(desertCivilizations);
}

} // namespace GameCore::Definition
