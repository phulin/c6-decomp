#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Improvement_XP2CollectionBuilder {
public:
    // XP2 declaration 0x2200f40
    static GameCore::Definition::Improvement_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201030
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2201040
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
