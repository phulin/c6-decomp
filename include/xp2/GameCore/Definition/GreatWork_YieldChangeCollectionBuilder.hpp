#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class GreatWork_YieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21fe2c0
    static GameCore::Definition::GreatWork_YieldChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fe380
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fe390
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
