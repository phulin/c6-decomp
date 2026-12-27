#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class StartingBoostedTechnology; }

namespace GameCore::Definition {

class StartingBoostedTechnologyCollectionBuilder {
public:
    // XP2 declaration 0x2218680
    static GameCore::Definition::StartingBoostedTechnology * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2218720
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2218730
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
