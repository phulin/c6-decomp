#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class VotingBlockerCollectionBuilder {
public:
    // XP2 declaration 0x221f270
    static GameCore::Definition::VotingBlocker * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221f350
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221f360
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
