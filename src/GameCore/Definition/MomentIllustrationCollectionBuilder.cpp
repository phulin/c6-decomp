#include "GameCore/Definition/MomentIllustrationCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/MomentIllustration.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203200
GameCore::Definition::MomentIllustration * MomentIllustrationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223f390
    auto* row = new MomentIllustration();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGameDataType(query->GetText(1));
    row->SetMomentDataType(query->GetText(2));
    row->SetMomentIllustrationType(query->GetText(3));
    row->SetTexture(query->GetText(4));
    return row;
}

// Linux XP2 RVA 0x22032e0
const char * MomentIllustrationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MomentIllustrations";
}

// Linux XP2 RVA 0x22032f0
const char * MomentIllustrationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GameDataType, MomentDataType, MomentIllustrationType, Texture FROM MomentIllustrations"
           " ORDER BY rowid";
}

} // namespace GameCore::Definition
