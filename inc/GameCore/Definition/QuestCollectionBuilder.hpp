#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Quest; }

namespace GameCore::Definition {

class QuestCollectionBuilder {
public:
    // XP2 declaration 0x2207ba0
    static GameCore::Definition::Quest * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2207d60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2207d70
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
