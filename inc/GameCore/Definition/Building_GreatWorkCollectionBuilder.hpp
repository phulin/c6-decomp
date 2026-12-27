#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building_GreatWork; }

namespace GameCore::Definition {

class Building_GreatWorkCollectionBuilder {
public:
    // XP2 declaration 0x21edef0
    static GameCore::Definition::Building_GreatWork * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ee0d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ee0e0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
