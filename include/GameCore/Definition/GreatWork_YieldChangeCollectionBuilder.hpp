#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class GreatWork_YieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21fe2c0
    static GameCore::Definition::GreatWork_YieldChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
