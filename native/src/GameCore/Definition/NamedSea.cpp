#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/NamedSea.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x22409e0
void GameCore::Definition::NamedSea::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x229a470
int32 GameCore::Definition::NamedSea::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22ec640
void GameCore::Definition::NamedSea::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22ecb70
uint32 GameCore::Definition::NamedSea::GetTypeHash() const {
    return m_NamedSeaTypeHash;
}

// Linux XP2 RVA 0x2df2f70
uint32 GameCore::Definition::NamedSea::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x22042d0
void NamedSea::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x22042f0
void NamedSea::SetNamedSeaType(const char * namedSeaType) {
    if (namedSeaType) {
        m_NamedSeaType = namedSeaType;
        m_NamedSeaTypeHash = GameCore::Utilities::MakeHash(namedSeaType);
    } else {
        m_NamedSeaType.Empty();
        m_NamedSeaTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231d280
void NamedSea::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d2b0
const char * NamedSea::GetTypeName() const {
    return m_NamedSeaType.c_str();
}

// Linux XP2 RVA 0x2df29a0
const char * NamedSea::GetName() const { return m_Name.c_str(); }

// Linux XP2 RVA 0x2240970
NamedSea::NamedSea() = default;

// Linux XP2 RVA 0x227e590
// Linux XP2 RVA 0x227e5d0
NamedSea::~NamedSea() = default;

// Linux XP2 RVA 0x2df2ff0
const CivilizationReferenceCollection & NamedSea::GetSeaCivilizations() const {
    return m_SeaCivilizations;
}

// Linux XP2 RVA 0x229a490
void NamedSea::SetSeaCivilizations(CivilizationReferenceCollection && seaCivilizations) {
    m_SeaCivilizations = std::move(seaCivilizations);
}

} // namespace GameCore::Definition
