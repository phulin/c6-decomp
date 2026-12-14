#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class GovernorPromotionCollectionBuilder {
public:
    // XP2 declaration 0x21fb9c0
    static GameCore::Definition::GovernorPromotion * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fbae0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fbaf0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
