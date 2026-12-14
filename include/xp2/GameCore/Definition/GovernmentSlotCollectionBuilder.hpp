#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class GovernmentSlotCollectionBuilder {
public:
    // XP2 declaration 0x21faf90
    static GameCore::Definition::GovernmentSlot * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fb050
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fb060
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
