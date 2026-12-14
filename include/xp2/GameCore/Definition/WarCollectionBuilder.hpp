#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class WarCollectionBuilder {
public:
    // XP2 declaration 0x221f6b0
    static GameCore::Definition::War * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221f7b0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221f7c0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
