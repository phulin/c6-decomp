#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/NamedMountain.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2240080
void GameCore::Definition::NamedMountain::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x229a140
int32 GameCore::Definition::NamedMountain::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22ea4b0
void GameCore::Definition::NamedMountain::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22ea9e0
uint32 GameCore::Definition::NamedMountain::GetTypeHash() const {
    return m_NamedMountainTypeHash;
}

// Linux XP2 RVA 0x295db10
uint32 GameCore::Definition::NamedMountain::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203be0
void NamedMountain::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x2203c00
void NamedMountain::SetNamedMountainType(const char * namedMountainType) {
    if (namedMountainType) {
        m_NamedMountainType = namedMountainType;
        m_NamedMountainTypeHash = GameCore::Utilities::MakeHash(namedMountainType);
    } else {
        m_NamedMountainType.Empty();
        m_NamedMountainTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231d190
void NamedMountain::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d1c0
const char * NamedMountain::GetTypeName() const {
    return m_NamedMountainType.c_str();
}

// Linux XP2 RVA 0x295dc80
const char * NamedMountain::GetName() const { return m_Name.c_str(); }

// Linux XP2 RVA 0x2240010
NamedMountain::NamedMountain() = default;

// Linux XP2 RVA 0x227e380
// Linux XP2 RVA 0x227e3c0
NamedMountain::~NamedMountain() = default;

// Linux XP2 RVA 0x2df2c30
const CivilizationReferenceCollection & NamedMountain::GetMountainCivilizations() const {
    return m_MountainCivilizations;
}

// Linux XP2 RVA 0x229a160
void NamedMountain::SetMountainCivilizations(CivilizationReferenceCollection && mountainCivilizations) {
    m_MountainCivilizations = std::move(mountainCivilizations);
}

} // namespace GameCore::Definition
