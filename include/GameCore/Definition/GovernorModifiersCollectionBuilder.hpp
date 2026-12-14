#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class GovernorModifiersCollectionBuilder {
public:
    // XP2 declaration 0x21fb880
    static GameCore::Definition::GovernorModifiers * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
