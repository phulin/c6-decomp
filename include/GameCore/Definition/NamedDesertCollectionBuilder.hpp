#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class NamedDesertCollectionBuilder {
public:
    // XP2 declaration 0x22037a0
    static GameCore::Definition::NamedDesert * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
