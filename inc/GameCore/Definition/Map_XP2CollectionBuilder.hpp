#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Map_XP2; }

namespace GameCore::Definition {

class Map_XP2CollectionBuilder {
public:
    // XP2 declaration 0x22025f0
    static GameCore::Definition::Map_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2202720
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2202730
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
