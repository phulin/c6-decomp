#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class KindCollectionBuilder {
public:
    // XP2 declaration 0x2201290
    static GameCore::Definition::Kind * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
