#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class BonusMinorStartingUnitCollectionBuilder {
public:
    // XP2 declaration 0x21eb3f0
    static GameCore::Definition::BonusMinorStartingUnit * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eb550
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eb560
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
