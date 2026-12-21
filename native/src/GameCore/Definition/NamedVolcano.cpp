#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/NamedVolcano.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2240d00
void GameCore::Definition::NamedVolcano::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x229a580
int32 GameCore::Definition::NamedVolcano::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22ed170
void GameCore::Definition::NamedVolcano::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22ed6a0
uint32 GameCore::Definition::NamedVolcano::GetTypeHash() const {
    return m_NamedVolcanoTypeHash;
}

// Linux XP2 RVA 0x2907600
uint32 GameCore::Definition::NamedVolcano::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204520
void NamedVolcano::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x2204540
void NamedVolcano::SetNamedVolcanoType(const char * namedVolcanoType) {
    if (namedVolcanoType) {
        m_NamedVolcanoType = namedVolcanoType;
        m_NamedVolcanoTypeHash = GameCore::Utilities::MakeHash(namedVolcanoType);
    } else {
        m_NamedVolcanoType.Empty();
        m_NamedVolcanoTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231d2d0
void NamedVolcano::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d300
const char * NamedVolcano::GetTypeName() const {
    return m_NamedVolcanoType.c_str();
}

// Linux XP2 RVA 0x295dee0
const char * NamedVolcano::GetName() const { return m_Name.c_str(); }

// Linux XP2 RVA 0x2240c90
NamedVolcano::NamedVolcano() = default;

// Linux XP2 RVA 0x227e640
// Linux XP2 RVA 0x227e680
NamedVolcano::~NamedVolcano() = default;

// Linux XP2 RVA 0x2dd96e0
const CivilizationReferenceCollection & NamedVolcano::GetVolcanoCivilizations() const {
    return m_VolcanoCivilizations;
}

// Linux XP2 RVA 0x229a5a0
void NamedVolcano::SetVolcanoCivilizations(CivilizationReferenceCollection && volcanoCivilizations) {
    m_VolcanoCivilizations = std::move(volcanoCivilizations);
}

} // namespace GameCore::Definition
