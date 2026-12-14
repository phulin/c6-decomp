#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class BarbarianTribe_ExtraUnitCollectionBuilder {
public:
    // XP2 declaration 0x21ea6b0
    static GameCore::Definition::BarbarianTribe_ExtraUnit * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
