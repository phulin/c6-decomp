#pragma once
#include "GameCore/Definition/ProposalBlockerCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * ProposalBlockerCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ProposalBlockers";
}
}
namespace GameCore::Definition {
inline const char * ProposalBlockerCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, ProposalBlockerType FROM ProposalBlockers ORDER BY rowid";
}
}
