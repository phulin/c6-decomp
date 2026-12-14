#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class DifficultyCollectionBuilder {
public:
    // XP2 declaration 0x21f22e0
    static GameCore::Definition::Difficulty * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
