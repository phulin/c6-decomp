#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class UnitReplaceCollectionBuilder {
public:
    // XP2 declaration 0x221ded0
    static GameCore::Definition::UnitReplace * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
