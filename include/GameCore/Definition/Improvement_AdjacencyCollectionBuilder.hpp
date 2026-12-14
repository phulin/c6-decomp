#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class Improvement_AdjacencyCollectionBuilder {
public:
    static GameCore::Definition::Improvement_Adjacency * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
