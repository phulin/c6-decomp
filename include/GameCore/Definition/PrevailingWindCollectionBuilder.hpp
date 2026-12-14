#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class PrevailingWindCollectionBuilder {
public:
    // XP2 declaration 0x2205c90
    static GameCore::Definition::PrevailingWind * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
