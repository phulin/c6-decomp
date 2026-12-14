#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class SeasonCollectionBuilder {
public:
    // XP2 declaration 0x2217690
    static GameCore::Definition::Season * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217730
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217740
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
