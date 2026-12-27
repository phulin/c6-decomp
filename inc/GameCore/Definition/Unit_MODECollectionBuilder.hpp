#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Unit_MODE; }

namespace GameCore::Definition {

class Unit_MODECollectionBuilder {
public:
    // XP2 declaration 0x221e4d0
    static GameCore::Definition::Unit_MODE * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221e570
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221e580
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
