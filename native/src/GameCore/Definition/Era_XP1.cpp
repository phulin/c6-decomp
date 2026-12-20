#include "GameCore/Definition/Era_XP1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2232ed0
void GameCore::Definition::Era_XP1::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2232f00
void GameCore::Definition::Era_XP1::SetLiberatedEnvoys(int32 liberatedEnvoys) {
    this->m_LiberatedEnvoys = liberatedEnvoys;
}

// Linux XP2 RVA 0x22c8ca0
void GameCore::Definition::Era_XP1::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22c91d0
uint32 GameCore::Definition::Era_XP1::GetTypeHash() const {
    return m_EraTypeHash;
}

// Linux XP2 RVA 0x2b25ae0
int32 GameCore::Definition::Era_XP1::GetLiberatedEnvoys() const {
    return m_LiberatedEnvoys;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f7f40
void Era_XP1::SetEraType(const char * eraType) {
    m_EraType = eraType ? eraType : "";
    m_EraTypeHash = eraType ? GameCore::Utilities::MakeHash(eraType) : 0;
}

// Linux XP2 RVA 0x231bdf0
void Era_XP1::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231be20
const char * Era_XP1::GetTypeName() const {
    return m_EraType.c_str();
}

} // namespace GameCore::Definition
