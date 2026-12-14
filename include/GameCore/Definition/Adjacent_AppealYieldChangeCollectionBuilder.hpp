#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class Adjacent_AppealYieldChangeCollectionBuilder {
public:
    static GameCore::Definition::Adjacent_AppealYieldChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
