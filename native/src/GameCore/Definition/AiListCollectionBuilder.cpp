#include "GameCore/Definition/AiListCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/AiList.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8a10
GameCore::Definition::AiList * AiListCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<AiList>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAgendaType(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetLeaderType(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    row->SetListType(query->GetText(3));
    row->SetMaxDifficulty(query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(4));
    row->SetMinDifficulty(query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(5));
    row->SetSystem(query->GetText(6));
    return row.release();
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
