#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class StartingBoostedCivicCollectionBuilder {
public:
    // XP2 declaration 0x2218580
    static GameCore::Definition::StartingBoostedCivic * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2218620
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2218630
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
