#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement_Adjacency; }

namespace GameCore::Definition {

class Improvement_AdjacencyCollectionBuilder {
public:
    // XP2 declaration 0x21ffca0
    static GameCore::Definition::Improvement_Adjacency * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ffd40
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ffd50
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
