#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Adjacency_YieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21e7900
    static GameCore::Definition::Adjacency_YieldChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
