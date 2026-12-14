#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Project_XP2CollectionBuilder {
public:
    // XP2 declaration 0x2207160
    static GameCore::Definition::Project_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
