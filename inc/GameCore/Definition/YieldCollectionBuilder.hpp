#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Yield; }

namespace GameCore::Definition {

class YieldCollectionBuilder {
public:
    // XP2 declaration 0x221f850
    static GameCore::Definition::Yield * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221f960
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221f970
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
