#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class Adjacency_YieldChangeCollectionBuilder {
public:
    static GameCore::Definition::Adjacency_YieldChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
