#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/NamedOcean.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x22403a0
void GameCore::Definition::NamedOcean::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x229a250
int32 GameCore::Definition::NamedOcean::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22eafe0
void GameCore::Definition::NamedOcean::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22eb510
uint32 GameCore::Definition::NamedOcean::GetTypeHash() const {
    return m_NamedOceanTypeHash;
}

// Linux XP2 RVA 0x2df2e30
uint32 GameCore::Definition::NamedOcean::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203e30
void NamedOcean::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x2203e50
void NamedOcean::SetNamedOceanType(const char * namedOceanType) {
    if (namedOceanType) {
        m_NamedOceanType = namedOceanType;
        m_NamedOceanTypeHash = GameCore::Utilities::MakeHash(namedOceanType);
    } else {
        m_NamedOceanType.Empty();
        m_NamedOceanTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231d1e0
void NamedOcean::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d210
const char * NamedOcean::GetTypeName() const {
    return m_NamedOceanType.c_str();
}

// Linux XP2 RVA 0x2df2a30
const char * NamedOcean::GetName() const { return m_Name.c_str(); }

// Linux XP2 RVA 0x2240330
NamedOcean::NamedOcean() = default;

// Linux XP2 RVA 0x227e430
// Linux XP2 RVA 0x227e470
NamedOcean::~NamedOcean() = default;

// Linux XP2 RVA 0x2df2eb0
const CivilizationReferenceCollection & NamedOcean::GetOceanCivilizations() const {
    return m_OceanCivilizations;
}

// Linux XP2 RVA 0x229a270
void NamedOcean::SetOceanCivilizations(CivilizationReferenceCollection && oceanCivilizations) {
    m_OceanCivilizations = std::move(oceanCivilizations);
}

} // namespace GameCore::Definition
