#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Building_YieldChangeCollectionBuilder {
public:
    static GameCore::Definition::Building_YieldChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
