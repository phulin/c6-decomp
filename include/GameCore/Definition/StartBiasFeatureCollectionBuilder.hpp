#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class StartBiasFeatureCollectionBuilder {
public:
    // XP2 declaration 0x2217c60
    static GameCore::Definition::StartBiasFeature * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
