#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Feature_AdjacentYieldCollectionBuilder {
public:
    // XP2 declaration 0x21f9260
    static GameCore::Definition::Feature_AdjacentYield * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
