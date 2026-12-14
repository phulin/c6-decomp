#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class GovernorPromotionCollectionBuilder {
public:
    // XP2 declaration 0x21fb9c0
    static GameCore::Definition::GovernorPromotion * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
