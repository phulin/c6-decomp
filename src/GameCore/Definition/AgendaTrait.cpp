#include "GameCore/Definition/AgendaTrait.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8410
void AgendaTrait::SetAgendaType(const char* agendaType) {
    m_AgendaType = agendaType ? agendaType : "";
}

// Linux XP2 RVA 0x21e8430
void AgendaTrait::SetTraitType(const char* traitType) {
    m_TraitType = traitType ? traitType : "";
}

// Linux XP2 RVA 0x2221130
AgendaTrait::AgendaTrait() = default;

// Linux XP2 RVA 0x2278340
// Linux XP2 RVA 0x2278370
AgendaTrait::~AgendaTrait() = default;

// Linux XP2 RVA 0x231aa40
void AgendaTrait::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2221190
    void AgendaTrait::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22a8150
    void AgendaTrait::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

}
