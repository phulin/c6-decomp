#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Improvement_InvalidAdjacentFeatureCollectionBuilder {
public:
    // XP2 declaration 0x2200070
    static GameCore::Definition::Improvement_InvalidAdjacentFeature * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
