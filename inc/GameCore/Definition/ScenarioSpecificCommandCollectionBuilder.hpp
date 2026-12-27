#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ScenarioSpecificCommand; }

namespace GameCore::Definition {

class ScenarioSpecificCommandCollectionBuilder {
public:
    // XP2 declaration 0x2217060
    static GameCore::Definition::ScenarioSpecificCommand * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217140
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217150
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
