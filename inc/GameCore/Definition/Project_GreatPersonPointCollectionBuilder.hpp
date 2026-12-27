#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Project_GreatPersonPoint; }

namespace GameCore::Definition {

class Project_GreatPersonPointCollectionBuilder {
public:
    // XP2 declaration 0x2206a20
    static GameCore::Definition::Project_GreatPersonPoint * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2206b20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2206b30
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
