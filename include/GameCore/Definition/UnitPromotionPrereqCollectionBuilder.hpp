#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class UnitPromotionPrereqCollectionBuilder {
public:
    // XP2 declaration 0x221ddb0
    static GameCore::Definition::UnitPromotionPrereq * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
