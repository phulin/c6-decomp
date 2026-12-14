#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Improvement_BonusYieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21ffe70
    static GameCore::Definition::Improvement_BonusYieldChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
