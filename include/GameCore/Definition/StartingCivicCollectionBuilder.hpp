#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class StartingCivicCollectionBuilder {
public:
    // XP2 declaration 0x22189e0
    static GameCore::Definition::StartingCivic * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
