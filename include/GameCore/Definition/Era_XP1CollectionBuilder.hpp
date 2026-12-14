#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Era_XP1CollectionBuilder {
public:
    // XP2 declaration 0x21f7f80
    static GameCore::Definition::Era_XP1 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
