#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class ProjectPrereqCollectionBuilder {
public:
    // XP2 declaration 0x2206740
    static GameCore::Definition::ProjectPrereq * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2206800
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2206810
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
