#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Policy_XP1CollectionBuilder {
public:
    // XP2 declaration 0x2205af0
    static GameCore::Definition::Policy_XP1 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2205c30
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2205c40
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
