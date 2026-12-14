#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class YieldCollectionBuilder {
public:
    // XP2 declaration 0x221f850
    static GameCore::Definition::Yield * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
