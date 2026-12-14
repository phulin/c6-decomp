#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Unit_XP2CollectionBuilder {
public:
    // XP2 declaration 0x221ea20
    static GameCore::Definition::Unit_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
