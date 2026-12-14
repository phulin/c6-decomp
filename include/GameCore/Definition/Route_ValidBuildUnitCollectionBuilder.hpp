#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class Route_ValidBuildUnitCollectionBuilder {
public:
    static GameCore::Definition::Route_ValidBuildUnit * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
