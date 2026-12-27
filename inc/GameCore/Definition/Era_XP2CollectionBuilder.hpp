#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Era_XP2; }

namespace GameCore::Definition {

class Era_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21f8150
    static GameCore::Definition::Era_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f82d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f82e0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
