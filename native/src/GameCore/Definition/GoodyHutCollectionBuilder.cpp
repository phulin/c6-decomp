#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/GoodyHutCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GoodyHut.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fa140
GameCore::Definition::GoodyHut * GoodyHutCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22357a0
    auto* row = new GoodyHut();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGoodyHutType(query->GetText(1));
    row->SetImprovementType(query->GetText(2));
    row->SetIsShowMoment(query->GetBool(3));
    row->SetWeight(query->GetInt(4));
    return row;
}

// Linux XP2 RVA 0x21fa220
const char * GoodyHutCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GoodyHuts";
}

// Linux XP2 RVA 0x21fa230
const char * GoodyHutCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GoodyHutType, ImprovementType, ShowMoment, Weight FROM GoodyHuts ORDER BY rowid";
}

} // namespace GameCore::Definition
