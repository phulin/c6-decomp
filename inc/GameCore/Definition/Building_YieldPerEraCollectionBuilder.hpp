#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building_YieldPerEra; }

namespace GameCore::Definition {

class Building_YieldPerEraCollectionBuilder {
public:
    // XP2 declaration 0x21eeae0
    static GameCore::Definition::Building_YieldPerEra * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eeba0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eebb0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
