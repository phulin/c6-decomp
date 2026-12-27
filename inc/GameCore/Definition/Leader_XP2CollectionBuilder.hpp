#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Leader_XP2; }

namespace GameCore::Definition {

class Leader_XP2CollectionBuilder {
public:
    // XP2 declaration 0x2201850
    static GameCore::Definition::Leader_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201930
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2201940
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
