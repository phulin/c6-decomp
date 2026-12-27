#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/AiListCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/AiList.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8a10
GameCore::Definition::AiList * AiListCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22214d0
    auto* row = new AiList();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAgendaType(nullptr);
    } else {
        row->SetAgendaType(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetLeaderType(nullptr);
    } else {
        row->SetLeaderType(query->GetText(2));
    }
    row->SetListType(query->GetText(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMaxDifficulty(nullptr);
    } else {
        row->SetMaxDifficulty(query->GetText(4));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMinDifficulty(nullptr);
    } else {
        row->SetMinDifficulty(query->GetText(5));
    }
    row->SetSystem(query->GetText(6));
    return row;
}

// Linux XP2 RVA 0x21e8bb0
const char * AiListCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AiLists";
}

// Linux XP2 RVA 0x21e8bc0
const char * AiListCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaType, LeaderType, ListType, MaxDifficulty, MinDifficulty, System FROM AiLists "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition
