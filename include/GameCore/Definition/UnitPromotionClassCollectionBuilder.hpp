#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class UnitPromotionClassCollectionBuilder {
public:
    // XP2 declaration 0x221dca0
    static GameCore::Definition::UnitPromotionClass * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221dd50
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221dd60
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
