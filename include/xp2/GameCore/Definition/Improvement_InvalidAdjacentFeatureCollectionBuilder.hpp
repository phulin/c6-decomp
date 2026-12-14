#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Improvement_InvalidAdjacentFeatureCollectionBuilder {
public:
    // XP2 declaration 0x2200070
    static GameCore::Definition::Improvement_InvalidAdjacentFeature * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2200110
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2200120
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
