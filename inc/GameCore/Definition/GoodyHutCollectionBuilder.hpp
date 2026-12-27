#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GoodyHut; }

namespace GameCore::Definition {

class GoodyHutCollectionBuilder {
public:
    // XP2 declaration 0x21fa140
    static GameCore::Definition::GoodyHut * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fa220
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fa230
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
