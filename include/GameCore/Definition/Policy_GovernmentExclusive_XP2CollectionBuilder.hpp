#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Policy_GovernmentExclusive_XP2CollectionBuilder {
public:
    // XP2 declaration 0x22058f0
    static GameCore::Definition::Policy_GovernmentExclusive_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
