#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement_MODE; }

namespace GameCore::Definition {

class Improvement_MODECollectionBuilder {
public:
    // XP2 declaration 0x2200190
    static GameCore::Definition::Improvement_MODE * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2200250
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2200260
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
