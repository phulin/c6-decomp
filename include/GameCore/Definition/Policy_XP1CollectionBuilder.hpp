#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Policy_XP1CollectionBuilder {
public:
    // XP2 declaration 0x2205af0
    static GameCore::Definition::Policy_XP1 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
