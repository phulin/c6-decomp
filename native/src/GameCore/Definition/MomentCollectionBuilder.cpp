#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/MomentCollectionBuilder.hpp"
#include "GameCore/Definition/Moment.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2202fd0
const char * MomentCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Moments";
}

// Linux XP2 RVA 0x2202fe0
const char * MomentCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BackgroundTexture, CommemorationType, Description, EraScore, IconTexture, "
           "InstanceDescription, InterestLevel, MaximumGameEra, MinimumGameEra, MomentIllustrationType, "
           "MomentType, Name, ObsoleteEra, RepeatTurnCooldown FROM Moments ORDER BY rowid";
}

// Linux XP2 RVA 0x2202c10
Moment * MomentCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223ed30
    auto* row = new Moment();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetBackgroundTexture(nullptr);
    } else {
        row->SetBackgroundTexture(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCommemorationType(nullptr);
    } else {
        row->SetCommemorationType(query->GetText(2));
    }
    row->SetDescription(query->GetText(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEraScore(Optional<int>(nullptr));
    } else {
        row->SetEraScore(Optional<int>(query->GetInt(4)));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIconTexture(nullptr);
    } else {
        row->SetIconTexture(query->GetText(5));
    }
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetInstanceDescription(nullptr);
    } else {
        row->SetInstanceDescription(query->GetText(6));
    }
    row->SetInterestLevel(query->GetInt(7));
    if (query->ColumnType(8) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMaximumGameEra(nullptr);
    } else {
        row->SetMaximumGameEra(query->GetText(8));
    }
    if (query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMinimumGameEra(nullptr);
    } else {
        row->SetMinimumGameEra(query->GetText(9));
    }
    if (query->ColumnType(10) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMomentIllustrationType(nullptr);
    } else {
        row->SetMomentIllustrationType(query->GetText(10));
    }
    row->SetMomentType(query->GetText(11));
    row->SetName(query->GetText(12));
    if (query->ColumnType(13) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetObsoleteEra(nullptr);
    } else {
        row->SetObsoleteEra(query->GetText(13));
    }
    if (query->ColumnType(14) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRepeatTurnCooldown(Optional<int>(nullptr));
    } else {
        row->SetRepeatTurnCooldown(Optional<int>(query->GetInt(14)));
    }
    return row;
}

} // namespace GameCore::Definition
