#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class CommemorationModifiersCollectionBuilder {
public:
    // XP2 declaration 0x21f04d0
    static GameCore::Definition::CommemorationModifiers * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
