#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Improvement_ValidAdjacentResourceCollectionBuilder {
public:
    // XP2 declaration 0x2200580
    static GameCore::Definition::Improvement_ValidAdjacentResource * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2200620
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2200630
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
