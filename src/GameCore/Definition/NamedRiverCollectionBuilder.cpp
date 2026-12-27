#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/NamedRiverCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NamedRiver.hpp"
#include "au/GameCore/Definition/NamedRiverCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22040e0
GameCore::Definition::NamedRiver * NamedRiverCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2240650
    auto* row = new NamedRiver();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetNamedRiverType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
