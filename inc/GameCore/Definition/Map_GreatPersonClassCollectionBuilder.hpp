#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Map_GreatPersonClass; }

namespace GameCore::Definition {

class Map_GreatPersonClassCollectionBuilder {
public:
    // XP2 declaration 0x2202460
    static GameCore::Definition::Map_GreatPersonClass * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2202570
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2202580
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
