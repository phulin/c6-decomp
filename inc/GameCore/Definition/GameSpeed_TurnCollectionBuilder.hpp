#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GameSpeed_Turn; }

namespace GameCore::Definition {

class GameSpeed_TurnCollectionBuilder {
public:
    // XP2 declaration 0x21f9ff0
    static GameCore::Definition::GameSpeed_Turn * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fa0b0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fa0c0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
