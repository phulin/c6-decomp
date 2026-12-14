#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Improvement_BonusYieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21ffe70
    static GameCore::Definition::Improvement_BonusYieldChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fffd0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fffe0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
