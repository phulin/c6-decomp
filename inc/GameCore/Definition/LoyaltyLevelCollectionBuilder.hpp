#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class LoyaltyLevel; }

namespace GameCore::Definition {

class LoyaltyLevelCollectionBuilder {
public:
    // XP2 declaration 0x2201a10
    static GameCore::Definition::LoyaltyLevel * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201b70
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2201b80
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
