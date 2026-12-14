#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class ProjectCollectionBuilder {
public:
    // XP2 declaration 0x2206200
    static GameCore::Definition::Project * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
