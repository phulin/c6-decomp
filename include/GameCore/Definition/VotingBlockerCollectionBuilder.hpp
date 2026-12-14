#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class VotingBlockerCollectionBuilder {
public:
    // XP2 declaration 0x221f270
    static GameCore::Definition::VotingBlocker * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
