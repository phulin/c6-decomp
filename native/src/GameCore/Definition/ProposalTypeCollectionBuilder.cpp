#include "GameCore/Definition/ProposalTypeCollectionBuilder.hpp"
#include "GameCore/Definition/ProposalType.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22078a0
const char * ProposalTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ProposalTypes";
}

// Linux XP2 RVA 0x22078b0
const char * ProposalTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BigVersion, Description, Icon, Name, ProposalType, Sort FROM ProposalTypes ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
