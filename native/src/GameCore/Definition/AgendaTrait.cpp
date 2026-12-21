#include "String/BasicT.inl"
#include "GameCore/Definition/AgendaTrait.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x2221190
void GameCore::Definition::AgendaTrait::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22a8150
void GameCore::Definition::AgendaTrait::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8410
void AgendaTrait::SetAgendaType(const char * agendaType) {
    if (agendaType) {
        m_AgendaType = agendaType;
    } else {
        m_AgendaType.Empty();
    }
}

// Linux XP2 RVA 0x21e8430
void AgendaTrait::SetTraitType(const char * traitType) {
    if (traitType) {
        m_TraitType = traitType;
    } else {
        m_TraitType.Empty();
    }
}

// Linux XP2 RVA 0x231aa40
void AgendaTrait::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2221130
AgendaTrait::AgendaTrait() = default;

// Linux XP2 RVA 0x2278340
// Linux XP2 RVA 0x2278370
AgendaTrait::~AgendaTrait() = default;

} // namespace GameCore::Definition
