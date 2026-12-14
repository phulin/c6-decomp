#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class KindCollectionBuilder {
public:
    // XP2 declaration 0x2201290
    static GameCore::Definition::Kind * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201330
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2201340
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
