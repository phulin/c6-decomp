#include "GameCore/Definition/AgendaTag.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2220ff0
void GameCore::Definition::AgendaTag::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2282e00
int32 GameCore::Definition::AgendaTag::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22a7940
void GameCore::Definition::AgendaTag::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22a7e70
uint32 GameCore::Definition::AgendaTag::GetTypeHash() const {
    return m_AgendaTagTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8320
void AgendaTag::SetAgendaTagType(const char * agendaTagType) {
    m_AgendaTagType = agendaTagType ? agendaTagType : "";
    m_AgendaTagTypeHash = agendaTagType ? GameCore::Utilities::MakeHash(agendaTagType) : 0;
}

// Linux XP2 RVA 0x231a9e0
void AgendaTag::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231aa10
const char * AgendaTag::GetTypeName() const {
    return m_AgendaTagType.c_str();
}

} // namespace GameCore::Definition
