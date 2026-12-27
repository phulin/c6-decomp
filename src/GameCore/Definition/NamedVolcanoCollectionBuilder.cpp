#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/NamedVolcanoCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NamedVolcano.hpp"
#include "au/GameCore/Definition/NamedVolcanoCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204580
GameCore::Definition::NamedVolcano * NamedVolcanoCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2240c90
    auto* row = new NamedVolcano();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetNamedVolcanoType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
