#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class DifficultyCollectionBuilder {
public:
    static GameCore::Definition::Difficulty * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
