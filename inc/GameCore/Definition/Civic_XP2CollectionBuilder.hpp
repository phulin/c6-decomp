#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic_XP2; }

namespace GameCore::Definition {

class Civic_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21ef850
    static GameCore::Definition::Civic_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ef910
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ef920
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
