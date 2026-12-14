#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class QuestCollectionBuilder {
public:
    // XP2 declaration 0x2207ba0
    static GameCore::Definition::Quest * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2207d60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2207d70
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
