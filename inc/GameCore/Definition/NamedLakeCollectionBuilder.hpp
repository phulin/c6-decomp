#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedLake; }

namespace GameCore::Definition {

class NamedLakeCollectionBuilder {
public:
    // XP2 declaration 0x22039f0
    static GameCore::Definition::NamedLake * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203aa0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203ab0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
