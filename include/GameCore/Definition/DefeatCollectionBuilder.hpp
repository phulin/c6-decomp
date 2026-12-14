#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class DefeatCollectionBuilder {
public:
    // XP2 declaration 0x21f1d70
    static GameCore::Definition::Defeat * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
