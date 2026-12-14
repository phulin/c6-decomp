#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Improvement_MODECollectionBuilder {
public:
    // XP2 declaration 0x2200190
    static GameCore::Definition::Improvement_MODE * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
