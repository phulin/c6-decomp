#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Government_XP2; }

namespace GameCore::Definition {

class Government_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21fb320
    static GameCore::Definition::Government_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fb3c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fb3d0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
