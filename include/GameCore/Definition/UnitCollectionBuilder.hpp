#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class UnitCollectionBuilder {
public:
    // XP2 declaration 0x221b780
    static GameCore::Definition::Unit * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
