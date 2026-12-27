#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Project; }

namespace GameCore::Definition {

class ProjectCollectionBuilder {
public:
    // XP2 declaration 0x2206200
    static GameCore::Definition::Project * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2206640
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2206650
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
