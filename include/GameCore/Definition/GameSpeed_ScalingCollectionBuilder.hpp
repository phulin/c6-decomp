#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class GameSpeed_ScalingCollectionBuilder {
public:
    static GameCore::Definition::GameSpeed_Scaling * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
