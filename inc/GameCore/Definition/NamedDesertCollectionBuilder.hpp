#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedDesert; }

namespace GameCore::Definition {

class NamedDesertCollectionBuilder {
public:
    // XP2 declaration 0x22037a0
    static GameCore::Definition::NamedDesert * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203850
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203860
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
