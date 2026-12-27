#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CivicRandomCost; }

namespace GameCore::Definition {

class CivicRandomCostCollectionBuilder {
public:
    // XP2 declaration 0x21ef740
    static GameCore::Definition::CivicRandomCost * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ef7e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ef7f0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
