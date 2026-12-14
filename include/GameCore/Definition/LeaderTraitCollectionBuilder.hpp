#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class LeaderTraitCollectionBuilder {
public:
    // XP2 declaration 0x22016f0
    static GameCore::Definition::LeaderTrait * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
