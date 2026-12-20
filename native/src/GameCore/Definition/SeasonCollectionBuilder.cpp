#include "GameCore/Definition/SeasonCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Season.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217690
GameCore::Definition::Season * SeasonCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<Season>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->GetText(1));
    row->SetSeasonType(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x2217730
const char * SeasonCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Seasons";
}

// Linux XP2 RVA 0x2217740
const char * SeasonCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, SeasonType FROM Seasons ORDER BY rowid";
}

} // namespace GameCore::Definition
