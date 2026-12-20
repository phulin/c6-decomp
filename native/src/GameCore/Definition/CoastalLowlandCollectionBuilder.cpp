#include "GameCore/Definition/CoastalLowlandCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/CoastalLowland.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0370
GameCore::Definition::CoastalLowland * CoastalLowlandCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<CoastalLowland>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCoastalLowlandType(query->GetText(1));
    row->SetDescription(query->GetText(2));
    row->SetFloodedEvent(query->GetText(3));
    row->SetName(query->GetText(4));
    row->SetSubmergedEvent(query->GetText(5));
    return row.release();
}

// Linux XP2 RVA 0x21f0470
const char * CoastalLowlandCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CoastalLowlands";
}

// Linux XP2 RVA 0x21f0480
const char * CoastalLowlandCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CoastalLowlandType, Description, FloodedEvent, Name, SubmergedEvent FROM "
           "CoastalLowlands ORDER BY rowid";
}

} // namespace GameCore::Definition
