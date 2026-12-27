#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Unit_XP2; }

namespace GameCore::Definition {

class Unit_XP2CollectionBuilder {
public:
    // XP2 declaration 0x221ea20
    static GameCore::Definition::Unit_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221ebf0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221ec00
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
