#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProposalType.h"
namespace GameCore::Definition {
inline const char * ProposalTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ProposalTypes";
}
}
namespace GameCore::Definition {
inline const char * ProposalTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BigVersion, Description, Icon, Name, ProposalType, Sort FROM ProposalTypes ORDER BY "
           "rowid";
}
}
