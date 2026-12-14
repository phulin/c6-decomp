#include "GameCore/Definition/ProposalTypeCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/ProposalType.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207720
ProposalType* ProposalTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<ProposalType>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsBigVersion(query->GetBool(1));
    row->SetDescription(query->GetText(2));
    row->SetIcon(query->ColumnType(3) == Database::Null ? std::nullopt : std::optional{query->GetInt(3)});
    row->SetName(query->GetText(4));
    row->SetProposalType(query->ColumnType(5) == Database::Null ? nullptr : query->GetText(5));
    row->SetSort(query->GetInt(6));
    return row.release();
}

// Linux XP2 RVA 0x22078a0
const char* ProposalTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ProposalTypes";
}

// Linux XP2 RVA 0x22078b0
const char* ProposalTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BigVersion, Description, Icon, Name, ProposalType, Sort FROM ProposalTypes ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
