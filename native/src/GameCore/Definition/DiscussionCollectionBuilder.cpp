#include "GameCore/Definition/DiscussionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Discussion.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f46f0
GameCore::Definition::Discussion * DiscussionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<Discussion>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->GetText(1));
    row->SetDiscussionType(query->GetText(2));
    row->SetEmergencyType(query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(3));
    row->SetName(query->GetText(4));
    row->SetProposalType(query->GetText(5));
    return row.release();
}

// Linux XP2 RVA 0x21f4820
const char * DiscussionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Discussions";
}

// Linux XP2 RVA 0x21f4830
const char * DiscussionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, DiscussionType, EmergencyType, Name, ProposalType FROM Discussions ORDER "
           "BY rowid";
}

} // namespace GameCore::Definition
