#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class PrevailingWind; }

namespace GameCore::Definition {

class PrevailingWindCollectionBuilder {
public:
    // XP2 declaration 0x2205c90
    static GameCore::Definition::PrevailingWind * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2205d60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2205d70
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
