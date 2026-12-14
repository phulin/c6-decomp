#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class NamedLakeCollectionBuilder {
public:
    // XP2 declaration 0x22039f0
    static GameCore::Definition::NamedLake * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203aa0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203ab0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
