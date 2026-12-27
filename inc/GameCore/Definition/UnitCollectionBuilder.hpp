#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Unit; }

namespace GameCore::Definition {

class UnitCollectionBuilder {
public:
    // XP2 declaration 0x221b780
    static GameCore::Definition::Unit * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221c180
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221c190
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
