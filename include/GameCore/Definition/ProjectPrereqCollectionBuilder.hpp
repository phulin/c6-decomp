#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class ProjectPrereqCollectionBuilder {
public:
    // XP2 declaration 0x2206740
    static GameCore::Definition::ProjectPrereq * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
