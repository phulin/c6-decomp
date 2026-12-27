#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building_XP2; }

namespace GameCore::Definition {

class Building_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21ee410
    static GameCore::Definition::Building_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ee610
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ee620
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
