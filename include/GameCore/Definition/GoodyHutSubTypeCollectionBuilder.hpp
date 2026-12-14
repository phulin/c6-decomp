#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class GoodyHutSubTypeCollectionBuilder {
public:
    static GameCore::Definition::GoodyHutSubType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
