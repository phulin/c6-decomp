#include "String/BasicT.inl"
#include "GameCore/Definition/Type.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2273310
void GameCore::Definition::Type::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2273320
void GameCore::Definition::Type::SetHash(int32 hash) {
    this->m_Hash = hash;
}

// Linux XP2 RVA 0x230eeb0
void GameCore::Definition::Type::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x230f3e0
uint32 GameCore::Definition::Type::GetTypeHash() const {
    return m_TypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x221ae00
void Type::SetKind(const char * kind) {
    m_Kind = kind ? kind : "";
}

// Linux XP2 RVA 0x221ae20
void Type::SetType(const char * type) {
    m_Type = type ? type : "";
    m_TypeHash = type ? GameCore::Utilities::MakeHash(type) : 0;
}

// Linux XP2 RVA 0x231ec40
void Type::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ec70
const char * Type::GetTypeName() const {
    return m_Type.c_str();
}

// Linux XP2 RVA 0x22732b0
Type::Type() = default;

// Linux XP2 RVA 0x2281140
// Linux XP2 RVA 0x2281170
Type::~Type() = default;

} // namespace GameCore::Definition
