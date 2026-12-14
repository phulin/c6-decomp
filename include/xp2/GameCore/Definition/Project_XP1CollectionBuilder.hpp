#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Project_XP1CollectionBuilder {
public:
    // XP2 declaration 0x2206f40
    static GameCore::Definition::Project_XP1 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2207000
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2207010
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
