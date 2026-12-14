#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class SeasonCollectionBuilder {
public:
    // XP2 declaration 0x2217690
    static GameCore::Definition::Season * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
