#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class AllowedMoveCollectionBuilder {
public:
    static GameCore::Definition::AllowedMove * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
