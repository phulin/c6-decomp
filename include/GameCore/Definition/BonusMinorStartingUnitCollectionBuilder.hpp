#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class BonusMinorStartingUnitCollectionBuilder {
public:
    // XP2 declaration 0x21eb3f0
    static GameCore::Definition::BonusMinorStartingUnit * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
