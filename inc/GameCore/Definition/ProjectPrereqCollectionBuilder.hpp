#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ProjectPrereq; }

namespace GameCore::Definition {

class ProjectPrereqCollectionBuilder {
public:
    // XP2 declaration 0x2206740
    static GameCore::Definition::ProjectPrereq * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2206800
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2206810
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
