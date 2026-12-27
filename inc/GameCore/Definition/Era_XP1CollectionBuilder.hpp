#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Era_XP1; }

namespace GameCore::Definition {

class Era_XP1CollectionBuilder {
public:
    // XP2 declaration 0x21f7f80
    static GameCore::Definition::Era_XP1 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f80f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f8100
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
