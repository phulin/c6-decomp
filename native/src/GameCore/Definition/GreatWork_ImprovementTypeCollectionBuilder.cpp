#include "GameCore/Definition/GreatWork_ImprovementTypeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GreatWork_ImprovementType.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fde60
GameCore::Definition::GreatWork_ImprovementType * GreatWork_ImprovementTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<GreatWork_ImprovementType>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGreatWorkType(query->GetText(1));
    row->SetImprovementType(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    row->SetResourceType(query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(3));
    return row.release();
}

// Linux XP2 RVA 0x21fdf60
const char * GreatWork_ImprovementTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatWorks_ImprovementType";
}

// Linux XP2 RVA 0x21fdf70
const char * GreatWork_ImprovementTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatWorkType, ImprovementType, ResourceType FROM GreatWorks_ImprovementType ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
