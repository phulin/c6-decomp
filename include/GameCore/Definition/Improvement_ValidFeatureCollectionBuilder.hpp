#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Improvement_ValidFeatureCollectionBuilder {
public:
    static GameCore::Definition::Improvement_ValidFeature * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
