#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class StartBiasFeatureCollectionBuilder {
public:
    static GameCore::Definition::StartBiasFeature * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
