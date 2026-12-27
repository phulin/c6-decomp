#include "GameCore/Definition/ProposalBlockerCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/ProposalBlocker.hpp"
#include "au/GameCore/Definition/ProposalBlockerCollectionBuilder.cpp.h"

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





} // namespace GameCore::Definition
