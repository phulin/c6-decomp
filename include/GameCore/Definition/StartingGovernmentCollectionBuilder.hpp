#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class StartingGovernmentCollectionBuilder {
public:
    // XP2 declaration 0x2218ae0
    static GameCore::Definition::StartingGovernment * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
