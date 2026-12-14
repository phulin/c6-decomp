#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class Improvement_InvalidAdjacentFeatureCollectionBuilder {
public:
    static GameCore::Definition::Improvement_InvalidAdjacentFeature * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
