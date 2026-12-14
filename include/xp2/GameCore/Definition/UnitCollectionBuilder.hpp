#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class UnitCollectionBuilder {
public:
    // XP2 declaration 0x221b780
    static GameCore::Definition::Unit * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221c180
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221c190
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
