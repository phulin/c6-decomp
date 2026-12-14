#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class Building_YieldDistrictCopyCollectionBuilder {
public:
    static GameCore::Definition::Building_YieldDistrictCopy * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
