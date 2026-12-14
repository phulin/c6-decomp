#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class GovernorPromotionSetCollectionBuilder {
public:
    // XP2 declaration 0x21fbf20
    static GameCore::Definition::GovernorPromotionSet * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fbfc0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fbfd0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
