#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class NamedDesertCollectionBuilder {
public:
    // XP2 declaration 0x22037a0
    static GameCore::Definition::NamedDesert * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203850
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203860
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
