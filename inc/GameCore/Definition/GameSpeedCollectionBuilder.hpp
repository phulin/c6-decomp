#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GameSpeed; }

namespace GameCore::Definition {

class GameSpeedCollectionBuilder {
public:
    // XP2 declaration 0x21f9b50
    static GameCore::Definition::GameSpeed * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9ce0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9cf0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
