#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/NamedRiver.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x22406c0
void GameCore::Definition::NamedRiver::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x229a360
int32 GameCore::Definition::NamedRiver::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22ebb10
void GameCore::Definition::NamedRiver::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22ec040
uint32 GameCore::Definition::NamedRiver::GetTypeHash() const {
    return m_NamedRiverTypeHash;
}

// Linux XP2 RVA 0x295dd30
uint32 GameCore::Definition::NamedRiver::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204080
void NamedRiver::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x22040a0
void NamedRiver::SetNamedRiverType(const char * namedRiverType) {
    if (namedRiverType) {
        m_NamedRiverType = namedRiverType;
        m_NamedRiverTypeHash = GameCore::Utilities::MakeHash(namedRiverType);
    } else {
        m_NamedRiverType.Empty();
        m_NamedRiverTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231d230
void NamedRiver::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d260
const char * NamedRiver::GetTypeName() const {
    return m_NamedRiverType.c_str();
}

// Linux XP2 RVA 0x295dea0
const char * NamedRiver::GetName() const { return m_Name.c_str(); }

// Linux XP2 RVA 0x2240650
NamedRiver::NamedRiver() = default;

// Linux XP2 RVA 0x227e4e0
// Linux XP2 RVA 0x227e520
NamedRiver::~NamedRiver() = default;

// Linux XP2 RVA 0x2dea2f0
const CivilizationReferenceCollection & NamedRiver::GetRiverCivilizations() const {
    return m_RiverCivilizations;
}

// Linux XP2 RVA 0x229a380
void NamedRiver::SetRiverCivilizations(CivilizationReferenceCollection && riverCivilizations) {
    m_RiverCivilizations = std::move(riverCivilizations);
}

} // namespace GameCore::Definition
