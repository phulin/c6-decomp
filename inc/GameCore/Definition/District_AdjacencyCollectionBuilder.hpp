#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class District_Adjacency; }

namespace GameCore::Definition {

class District_AdjacencyCollectionBuilder {
public:
    // XP2 declaration 0x21f54a0
    static GameCore::Definition::District_Adjacency * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f5540
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f5550
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
