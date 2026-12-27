#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building_GreatPersonPoint; }

namespace GameCore::Definition {

class Building_GreatPersonPointCollectionBuilder {
public:
    // XP2 declaration 0x21edd30
    static GameCore::Definition::Building_GreatPersonPoint * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eddf0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ede00
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
