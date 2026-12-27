#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/GossipCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Gossip.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fa7c0
GameCore::Definition::Gossip * GossipCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2235c10
    auto* row = new Gossip();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(1));
    }
    row->SetErasUntilObsolete(query->GetInt(2));
    row->SetIsFilter(query->GetBool(3));
    row->SetGossipType(query->GetText(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGroupType(nullptr);
    } else {
        row->SetGroupType(query->GetText(5));
    }
    row->SetLevelRequired(query->GetInt(6));
    row->SetMessage(query->GetText(7));
    row->SetVisibilityLevel(query->GetInt(8));
    return row;
}

// Linux XP2 RVA 0x21fa960
const char * GossipCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Gossips";
}

// Linux XP2 RVA 0x21fa970
const char * GossipCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, ErasUntilObsolete, Filter, GossipType, GroupType, LevelRequired, Message,"
           " VisibilityLevel FROM Gossips ORDER BY rowid";
}

} // namespace GameCore::Definition
