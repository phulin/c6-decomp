#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement_YieldChange; }

namespace GameCore::Definition {

class Improvement_YieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x2201090
    static GameCore::Definition::Improvement_YieldChange * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201150
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2201160
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
