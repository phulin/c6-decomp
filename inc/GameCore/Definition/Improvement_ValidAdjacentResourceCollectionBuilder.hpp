#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement_ValidAdjacentResource; }

namespace GameCore::Definition {

class Improvement_ValidAdjacentResourceCollectionBuilder {
public:
    // XP2 declaration 0x2200580
    static GameCore::Definition::Improvement_ValidAdjacentResource * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2200620
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2200630
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
