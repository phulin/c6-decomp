#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Project_XP2CollectionBuilder {
public:
    // XP2 declaration 0x2207160
    static GameCore::Definition::Project_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22073a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22073b0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
