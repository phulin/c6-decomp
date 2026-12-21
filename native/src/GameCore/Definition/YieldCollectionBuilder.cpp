#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/YieldCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Yield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221f850
GameCore::Definition::Yield * YieldCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2277a70
    auto* row = new Yield();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDefaultValue(query->GetFloat(1));
    row->SetIconString(query->GetText(2));
    row->SetName(query->GetText(3));
    row->SetOccupiedCityChange(query->GetFloat(4));
    row->SetYieldType(query->GetText(5));
    return row;
}

// Linux XP2 RVA 0x221f960
const char * YieldCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Yields";
}

// Linux XP2 RVA 0x221f970
const char * YieldCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DefaultValue, IconString, Name, OccupiedCityChange, YieldType FROM Yields ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
