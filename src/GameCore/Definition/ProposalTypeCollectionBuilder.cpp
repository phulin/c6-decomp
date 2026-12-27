#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/ProposalTypeCollectionBuilder.hpp"
#include "GameCore/Definition/ProposalType.hpp"
#include "au/GameCore/Definition/ProposalTypeCollectionBuilder.cpp.h"

namespace GameCore::Definition {





// Linux XP2 RVA 0x2207720
ProposalType * ProposalTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22440e0
    auto* row = new ProposalType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsBigVersion(query->GetBool(1));
    row->SetDescription(query->GetText(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIcon(Optional<int>(nullptr));
    } else {
        row->SetIcon(Optional<int>(query->GetInt(3)));
    }
    row->SetName(query->GetText(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetProposalType(nullptr);
    } else {
        row->SetProposalType(query->GetText(5));
    }
    row->SetSort(query->GetInt(6));
    return row;
}

} // namespace GameCore::Definition
