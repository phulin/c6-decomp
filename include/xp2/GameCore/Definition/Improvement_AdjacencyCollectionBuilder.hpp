#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Improvement_AdjacencyCollectionBuilder {
public:
    // XP2 declaration 0x21ffca0
    static GameCore::Definition::Improvement_Adjacency * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ffd40
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ffd50
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
