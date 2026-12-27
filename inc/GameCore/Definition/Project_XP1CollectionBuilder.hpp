#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Project_XP1; }

namespace GameCore::Definition {

class Project_XP1CollectionBuilder {
public:
    // XP2 declaration 0x2206f40
    static GameCore::Definition::Project_XP1 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2207000
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2207010
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
