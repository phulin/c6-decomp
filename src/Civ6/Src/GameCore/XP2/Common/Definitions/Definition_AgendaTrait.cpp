#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaTrait.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8450
GameCore::Definition::AgendaTrait * AgendaTraitCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2221130
    auto* row = new AgendaTrait();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAgendaType(query->GetText(1));
    row->SetTraitType(query->GetText(2));
    return row;
}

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

// Linux XP2 RVA 0x21e84f0
const char * AgendaTraitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AgendaTraits";
}

// Linux XP2 RVA 0x21e8500
const char * AgendaTraitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaType, TraitType FROM AgendaTraits ORDER BY rowid";
}

} // namespace GameCore::Definition
