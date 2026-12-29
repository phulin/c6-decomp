#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProposalBlocker.h"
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
