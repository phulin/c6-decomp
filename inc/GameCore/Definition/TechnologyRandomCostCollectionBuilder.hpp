#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class TechnologyRandomCost; }

namespace GameCore::Definition {

class TechnologyRandomCostCollectionBuilder {
public:
    // XP2 declaration 0x2219a00
    static GameCore::Definition::TechnologyRandomCost * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2219aa0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2219ab0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
