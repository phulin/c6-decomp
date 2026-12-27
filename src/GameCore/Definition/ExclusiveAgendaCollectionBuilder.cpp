#include "GameCore/Definition/ExclusiveAgendaCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/ExclusiveAgenda.hpp"
#include "au/GameCore/Definition/ExclusiveAgendaCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f8660
GameCore::Definition::ExclusiveAgenda * ExclusiveAgendaCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2233400
    auto* row = new ExclusiveAgenda();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAgendaOne(query->GetText(1));
    row->SetAgendaTwo(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
