#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class GameSpeed_TurnCollectionBuilder {
public:
    static GameCore::Definition::GameSpeed_Turn * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
