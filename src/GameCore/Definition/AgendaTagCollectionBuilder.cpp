#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/AgendaTagCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/AgendaTag.hpp"
#include "au/GameCore/Definition/AgendaTagCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8360
GameCore::Definition::AgendaTag * AgendaTagCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2220fa0
    auto* row = new AgendaTag();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAgendaTagType(query->GetText(1));
    return row;
}





} // namespace GameCore::Definition
