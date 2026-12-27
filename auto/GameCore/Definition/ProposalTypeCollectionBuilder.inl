#pragma once
#include "GameCore/Definition/ProposalTypeCollectionBuilder.hpp"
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
