#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class NamedLakeCollectionBuilder {
public:
    // XP2 declaration 0x22039f0
    static GameCore::Definition::NamedLake * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
