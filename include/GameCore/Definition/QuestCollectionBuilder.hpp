#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class QuestCollectionBuilder {
public:
    // XP2 declaration 0x2207ba0
    static GameCore::Definition::Quest * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
