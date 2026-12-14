#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class Improvement_YieldsOutsideTerritoryCollectionBuilder {
public:
    static GameCore::Definition::Improvement_YieldsOutsideTerritory * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
