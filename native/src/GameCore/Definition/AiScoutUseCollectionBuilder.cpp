#include "GameCore/Definition/AiScoutUseCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8d30
GameCore::Definition::AiScoutUse * AiScoutUseCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<AiScoutUse>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetScoutUseType(query->GetText(1));
    return row.release();
}

// Linux XP2 RVA 0x21e8db0
const char * AiScoutUseCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AiScoutUses";
}

// Linux XP2 RVA 0x21e8dc0
const char * AiScoutUseCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ScoutUseType FROM AiScoutUses ORDER BY rowid";
}

} // namespace GameCore::Definition
