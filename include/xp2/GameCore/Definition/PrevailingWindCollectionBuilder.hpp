#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class PrevailingWindCollectionBuilder {
public:
    // XP2 declaration 0x2205c90
    static GameCore::Definition::PrevailingWind * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2205d60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2205d70
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
