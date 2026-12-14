#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Improvement_YieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x2201090
    static GameCore::Definition::Improvement_YieldChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
