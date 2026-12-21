#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/NamedLake.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x223fd60
void GameCore::Definition::NamedLake::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x229a030
int32 GameCore::Definition::NamedLake::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22e9980
void GameCore::Definition::NamedLake::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22e9eb0
uint32 GameCore::Definition::NamedLake::GetTypeHash() const {
    return m_NamedLakeTypeHash;
}

// Linux XP2 RVA 0x2df2cf0
uint32 GameCore::Definition::NamedLake::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203990
void NamedLake::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x22039b0
void NamedLake::SetNamedLakeType(const char * namedLakeType) {
    if (namedLakeType) {
        m_NamedLakeType = namedLakeType;
        m_NamedLakeTypeHash = GameCore::Utilities::MakeHash(namedLakeType);
    } else {
        m_NamedLakeType.Empty();
        m_NamedLakeTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231d140
void NamedLake::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d170
const char * NamedLake::GetTypeName() const {
    return m_NamedLakeType.c_str();
}

// Linux XP2 RVA 0x2df2900
const char * NamedLake::GetName() const { return m_Name.c_str(); }

// Linux XP2 RVA 0x223fcf0
NamedLake::NamedLake() = default;

// Linux XP2 RVA 0x227e2d0
// Linux XP2 RVA 0x227e310
NamedLake::~NamedLake() = default;

// Linux XP2 RVA 0x2df2d70
const CivilizationReferenceCollection & NamedLake::GetLakeCivilizations() const {
    return m_LakeCivilizations;
}

// Linux XP2 RVA 0x229a050
void NamedLake::SetLakeCivilizations(CivilizationReferenceCollection && lakeCivilizations) {
    m_LakeCivilizations = std::move(lakeCivilizations);
}

} // namespace GameCore::Definition
