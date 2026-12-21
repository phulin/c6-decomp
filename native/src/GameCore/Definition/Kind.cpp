#include "String/BasicT.inl"
#include "GameCore/Definition/Kind.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x223d940
void GameCore::Definition::Kind::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x223d950
void GameCore::Definition::Kind::SetHash(int32 hash) {
    this->m_Hash = hash;
}

// Linux XP2 RVA 0x22e1f50
void GameCore::Definition::Kind::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201270
void Kind::SetKind(const char * kind) {
    if (kind) {
        m_Kind = kind;
    } else {
        m_Kind.Empty();
    }
}

// Linux XP2 RVA 0x231cc80
void Kind::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x223d900
Kind::Kind() = default;

// Linux XP2 RVA 0x227dac0
// Linux XP2 RVA 0x227daf0
Kind::~Kind() = default;

} // namespace GameCore::Definition
