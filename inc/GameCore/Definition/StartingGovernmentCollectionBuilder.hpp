#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class StartingGovernment; }

namespace GameCore::Definition {

class StartingGovernmentCollectionBuilder {
public:
    // XP2 declaration 0x2218ae0
    static GameCore::Definition::StartingGovernment * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2218ba0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2218bb0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
