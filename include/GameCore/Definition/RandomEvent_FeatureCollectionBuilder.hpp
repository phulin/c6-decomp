#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class RandomEvent_FeatureCollectionBuilder {
public:
    static GameCore::Definition::RandomEvent_Feature * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
