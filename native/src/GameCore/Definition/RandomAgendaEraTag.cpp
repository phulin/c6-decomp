#include "String/BasicT.inl"
#include "GameCore/Definition/RandomAgendaEraTag.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x22446b0
void GameCore::Definition::RandomAgendaEraTag::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22f74b0
void GameCore::Definition::RandomAgendaEraTag::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207fb0
void RandomAgendaEraTag::SetAgendaTag(const char * agendaTag) {
    if (agendaTag) {
        m_AgendaTag = agendaTag;
    } else {
        m_AgendaTag.Empty();
    }
}

// Linux XP2 RVA 0x2207fd0
void RandomAgendaEraTag::SetEraType(const char * eraType) {
    if (eraType) {
        m_EraType = eraType;
    } else {
        m_EraType.Empty();
    }
}

// Linux XP2 RVA 0x231d950
void RandomAgendaEraTag::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2244650
RandomAgendaEraTag::RandomAgendaEraTag() = default;

// Linux XP2 RVA 0x227f1c0
// Linux XP2 RVA 0x227f1f0
RandomAgendaEraTag::~RandomAgendaEraTag() = default;

} // namespace GameCore::Definition
