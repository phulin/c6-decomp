#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Difficulty; }

namespace GameCore::Definition {

class DifficultyCollectionBuilder {
public:
    // XP2 declaration 0x21f22e0
    static GameCore::Definition::Difficulty * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f2380
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f2390
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
