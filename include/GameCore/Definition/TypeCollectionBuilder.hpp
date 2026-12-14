#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class TypeCollectionBuilder {
public:
    // XP2 declaration 0x221ae60
    static GameCore::Definition::Type * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
