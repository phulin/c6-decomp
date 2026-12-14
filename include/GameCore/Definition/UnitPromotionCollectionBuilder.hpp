#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class UnitPromotionCollectionBuilder {
public:
    // XP2 declaration 0x221daa0
    static GameCore::Definition::UnitPromotion * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
