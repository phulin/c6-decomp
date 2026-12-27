#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Route; }

namespace GameCore::Definition {

class RouteCollectionBuilder {
public:
    // XP2 declaration 0x2216920
    static GameCore::Definition::Route * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2216ac0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2216ad0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
