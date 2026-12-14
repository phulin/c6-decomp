#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class UnitPromotionPrereqCollectionBuilder {
public:
    // XP2 declaration 0x221ddb0
    static GameCore::Definition::UnitPromotionPrereq * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221de50
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221de60
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
