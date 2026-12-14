#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class FeatureCollectionBuilder {
public:
    // XP2 declaration 0x21f8c40
    static GameCore::Definition::Feature * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
