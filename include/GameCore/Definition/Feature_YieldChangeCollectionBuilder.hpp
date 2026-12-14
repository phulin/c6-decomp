#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Feature_YieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21f9880
    static GameCore::Definition::Feature_YieldChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
