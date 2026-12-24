#include "GameCore/Definition/LeaderTraitCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/LeaderTrait.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22016f0
GameCore::Definition::LeaderTrait * LeaderTraitCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223e040
    auto* row = new LeaderTrait();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetLeaderType(query->GetText(1));
    row->SetTraitType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2201790
const char * LeaderTraitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from LeaderTraits";
}

// Linux XP2 RVA 0x22017a0
const char * LeaderTraitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, LeaderType, TraitType FROM LeaderTraits ORDER BY rowid";
}

} // namespace GameCore::Definition
