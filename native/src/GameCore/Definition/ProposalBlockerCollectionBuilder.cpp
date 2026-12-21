#include "GameCore/Definition/ProposalBlockerCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/ProposalBlocker.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22075a0
GameCore::Definition::ProposalBlocker * ProposalBlockerCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2244070
    auto* row = new ProposalBlocker();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->GetText(1));
    row->SetProposalBlockerType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2207640
const char * ProposalBlockerCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ProposalBlockers";
}

// Linux XP2 RVA 0x2207650
const char * ProposalBlockerCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, ProposalBlockerType FROM ProposalBlockers ORDER BY rowid";
}

} // namespace GameCore::Definition
