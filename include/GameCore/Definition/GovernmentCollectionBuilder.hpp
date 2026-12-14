#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class GovernmentCollectionBuilder {
public:
    // XP2 declaration 0x21fab80
    static GameCore::Definition::Government * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
