#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class GovernorPromotionModifierCollectionBuilder {
public:
    // XP2 declaration 0x21fbd10
    static GameCore::Definition::GovernorPromotionModifier * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fbdb0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fbdc0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
