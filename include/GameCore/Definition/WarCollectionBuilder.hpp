#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class WarCollectionBuilder {
public:
    // XP2 declaration 0x221f6b0
    static GameCore::Definition::War * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
