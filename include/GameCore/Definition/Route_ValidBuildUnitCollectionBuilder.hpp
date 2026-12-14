#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Route_ValidBuildUnitCollectionBuilder {
public:
    static GameCore::Definition::Route_ValidBuildUnit * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
