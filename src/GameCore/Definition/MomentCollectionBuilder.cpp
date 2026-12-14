#include "GameCore/Definition/MomentCollectionBuilder.hpp"
#include "Database/Interfaces.hpp"
#include "GameCore/Definition/Moment.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2202c10
Moment* MomentCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<Moment>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBackgroundTexture(query->ColumnType(1) == Database::Null ? nullptr : query->GetText(1));
    row->SetCommemorationType(query->ColumnType(2) == Database::Null ? nullptr : query->GetText(2));
    row->SetDescription(query->GetText(3));
    row->SetEraScore(query->ColumnType(4) == Database::Null ? std::nullopt : std::optional{query->GetInt(4)});
    row->SetIconTexture(query->ColumnType(5) == Database::Null ? nullptr : query->GetText(5));
    row->SetInstanceDescription(query->ColumnType(6) == Database::Null ? nullptr : query->GetText(6));
    row->SetInterestLevel(query->GetInt(7));
    row->SetMaximumGameEra(query->ColumnType(8) == Database::Null ? nullptr : query->GetText(8));
    row->SetMinimumGameEra(query->ColumnType(9) == Database::Null ? nullptr : query->GetText(9));
    row->SetMomentIllustrationType(query->ColumnType(10) == Database::Null ? nullptr : query->GetText(10));
    row->SetMomentType(query->GetText(11));
    row->SetName(query->GetText(12));
    row->SetObsoleteEra(query->ColumnType(13) == Database::Null ? nullptr : query->GetText(13));
    row->SetRepeatTurnCooldown(query->ColumnType(14) == Database::Null ? std::nullopt : std::optional{query->GetInt(14)});
    return row.release();
}

// Linux XP2 RVA 0x2202fd0
const char* MomentCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Moments";
}

// Linux XP2 RVA 0x2202fe0
const char* MomentCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BackgroundTexture, CommemorationType, Description, EraScore, IconTexture, "
           "InstanceDescription, InterestLevel, MaximumGameEra, MinimumGameEra, MomentIllustrationType, "
           "MomentType, Name, ObsoleteEra, RepeatTurnCooldown FROM Moments ORDER BY rowid";
}

} // namespace GameCore::Definition
