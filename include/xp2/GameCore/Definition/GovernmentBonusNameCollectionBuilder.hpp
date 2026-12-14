#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class GovernmentBonusNameCollectionBuilder {
public:
    // XP2 declaration 0x21fae90
    static GameCore::Definition::GovernmentBonusName * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21faf10
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21faf20
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
