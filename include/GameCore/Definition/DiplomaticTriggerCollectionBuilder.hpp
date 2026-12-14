#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class DiplomaticTriggerCollectionBuilder {
public:
    // XP2 declaration 0x21f3c40
    static GameCore::Definition::DiplomaticTrigger * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
