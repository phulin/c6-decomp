#include "GameCore/Definition/Improvement_ValidAdjacentResourceCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/improvement_valid_adjacent_resource.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200580
Improvement_ValidAdjacentResource* Improvement_ValidAdjacentResourceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<Improvement_ValidAdjacentResource>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetImprovementType(query->GetText(1));
    row->SetResourceType(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x2200620
const char* Improvement_ValidAdjacentResourceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_ValidAdjacentResources";
}

// Linux XP2 RVA 0x2200630
const char* Improvement_ValidAdjacentResourceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ImprovementType, ResourceType FROM Improvement_ValidAdjacentResources ORDER BY rowid";
}

} // namespace GameCore::Definition
