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
    m_AgendaTag = agendaTag ? agendaTag : "";
}

// Linux XP2 RVA 0x2207fd0
void RandomAgendaEraTag::SetEraType(const char * eraType) {
    m_EraType = eraType ? eraType : "";
}

// Linux XP2 RVA 0x231d950
void RandomAgendaEraTag::ResolveProperties(::Database::IDatabaseQuery1 *) {}

} // namespace GameCore::Definition
