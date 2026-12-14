#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class GovernmentSlotCollectionBuilder {
public:
    // XP2 declaration 0x21faf90
    static GameCore::Definition::GovernmentSlot * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
