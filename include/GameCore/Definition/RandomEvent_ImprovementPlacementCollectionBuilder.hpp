#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class RandomEvent_ImprovementPlacementCollectionBuilder {
public:
    static GameCore::Definition::RandomEvent_ImprovementPlacement * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
