#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class GreatWork_ValidSubTypeCollectionBuilder {
public:
    // XP2 declaration 0x21fe1a0
    static GameCore::Definition::GreatWork_ValidSubType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
