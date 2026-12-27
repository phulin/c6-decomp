#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement_XP2; }

namespace GameCore::Definition {

class Improvement_XP2CollectionBuilder {
public:
    // XP2 declaration 0x2200f40
    static GameCore::Definition::Improvement_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201030
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2201040
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
