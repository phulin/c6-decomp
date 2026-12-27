#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitOperation_XP2; }

namespace GameCore::Definition {

class UnitOperation_XP2CollectionBuilder {
public:
    // XP2 declaration 0x221d860
    static GameCore::Definition::UnitOperation_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221d920
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221d930
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
