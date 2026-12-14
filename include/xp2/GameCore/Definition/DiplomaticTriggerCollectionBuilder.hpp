#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticTriggerCollectionBuilder {
public:
    // XP2 declaration 0x21f3c40
    static GameCore::Definition::DiplomaticTrigger * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f3cc0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f3cd0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
