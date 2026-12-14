#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class ProposalTypeCollectionBuilder {
public:
    // XP2 declaration 0x2207720
    static GameCore::Definition::ProposalType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22078a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22078b0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
