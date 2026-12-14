#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Feature_AdjacentYieldCollectionBuilder {
public:
    // XP2 declaration 0x21f9260
    static GameCore::Definition::Feature_AdjacentYield * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9320
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9330
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
