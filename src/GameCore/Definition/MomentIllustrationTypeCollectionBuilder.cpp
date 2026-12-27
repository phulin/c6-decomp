#include "GameCore/Definition/MomentIllustrationTypeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/MomentIllustrationType.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203340
GameCore::Definition::MomentIllustrationType * MomentIllustrationTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223f430
    auto* row = new MomentIllustrationType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetMomentIllustrationType(query->GetText(1));
    return row;
}

// Linux XP2 RVA 0x22033c0
const char * MomentIllustrationTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MomentIllustrationTypes";
}

// Linux XP2 RVA 0x22033d0
const char * MomentIllustrationTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, MomentIllustrationType FROM MomentIllustrationTypes ORDER BY rowid";
}

} // namespace GameCore::Definition
