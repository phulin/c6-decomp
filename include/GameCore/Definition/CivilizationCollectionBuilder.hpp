#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class CivilizationCollectionBuilder {
public:
    // XP2 declaration 0x21efa90
    static GameCore::Definition::Civilization * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
