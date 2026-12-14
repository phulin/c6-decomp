#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class GovernorPromotionPrereqCollectionBuilder {
public:
    // XP2 declaration 0x21fbe20
    static GameCore::Definition::GovernorPromotionPrereq * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fbec0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fbed0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
