#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GoodyHutSubType_XP2; }

namespace GameCore::Definition {

class GoodyHutSubType_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21fa5a0
    static GameCore::Definition::GoodyHutSubType_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fa660
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fa670
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
