#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class GovernorCollectionBuilder {
public:
    // XP2 declaration 0x21fb540
    static GameCore::Definition::Governor * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fb700
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fb710
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
