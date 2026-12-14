#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class GovernorReplaceCollectionBuilder {
public:
    // XP2 declaration 0x21fc020
    static GameCore::Definition::GovernorReplace * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fc0c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fc0d0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
