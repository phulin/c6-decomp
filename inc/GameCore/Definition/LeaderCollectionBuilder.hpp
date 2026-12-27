#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Leader; }

namespace GameCore::Definition {

class LeaderCollectionBuilder {
public:
    // XP2 declaration 0x2201490
    static GameCore::Definition::Leader * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201640
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2201650
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
