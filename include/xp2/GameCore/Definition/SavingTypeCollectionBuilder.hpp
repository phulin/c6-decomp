#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class SavingTypeCollectionBuilder {
public:
    // XP2 declaration 0x2216f00
    static GameCore::Definition::SavingType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2216f80
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2216f90
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
