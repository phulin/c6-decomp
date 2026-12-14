#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class ComplimentModifiersCollectionBuilder {
public:
    // XP2 declaration 0x21f0ad0
    static GameCore::Definition::ComplimentModifiers * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
