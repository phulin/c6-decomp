#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class Feature_AdjacentYieldCollectionBuilder {
public:
    static GameCore::Definition::Feature_AdjacentYield * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
