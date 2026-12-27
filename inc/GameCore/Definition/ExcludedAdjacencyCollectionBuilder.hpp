#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ExcludedAdjacency; }

namespace GameCore::Definition {

class ExcludedAdjacencyCollectionBuilder {
public:
    // XP2 declaration 0x21f8330
    static GameCore::Definition::ExcludedAdjacency * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f83d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f83e0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
