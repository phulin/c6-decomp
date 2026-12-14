#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class DefeatCollectionBuilder {
public:
    // XP2 declaration 0x21f1d70
    static GameCore::Definition::Defeat * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f1f00
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f1f10
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
