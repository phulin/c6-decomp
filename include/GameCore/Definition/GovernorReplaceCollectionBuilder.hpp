#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class GovernorReplaceCollectionBuilder {
public:
    // XP2 declaration 0x21fc020
    static GameCore::Definition::GovernorReplace * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
