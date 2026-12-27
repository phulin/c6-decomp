#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class RandomEvent_PillagedImprovement; }

namespace GameCore::Definition {

class RandomEvent_PillagedImprovementCollectionBuilder {
public:
    // XP2 declaration 0x2209a80
    static GameCore::Definition::RandomEvent_PillagedImprovement * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2209b20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2209b30
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
