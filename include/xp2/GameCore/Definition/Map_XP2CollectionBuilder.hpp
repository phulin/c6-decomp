#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Map_XP2CollectionBuilder {
public:
    // XP2 declaration 0x22025f0
    static GameCore::Definition::Map_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2202720
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2202730
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
