#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class RandomEvent_NotificationCollectionBuilder {
public:
    // XP2 declaration 0x2209590
    static GameCore::Definition::RandomEvent_Notification * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22097a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22097b0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
