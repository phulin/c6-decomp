#include "GameCore/Definition/DifficultyCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Difficulty.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f22e0
GameCore::Definition::Difficulty * DifficultyCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222b7e0
    auto* row = new Difficulty();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDifficultyType(query->GetText(1));
    row->SetName(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21f2380
const char * DifficultyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Difficulties";
}

// Linux XP2 RVA 0x21f2390
const char * DifficultyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DifficultyType, Name FROM Difficulties ORDER BY rowid";
}

} // namespace GameCore::Definition
