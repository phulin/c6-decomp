#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Project_MODE; }

namespace GameCore::Definition {

class Project_MODECollectionBuilder {
public:
    // XP2 declaration 0x2206ca0
    static GameCore::Definition::Project_MODE * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2206da0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2206db0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
