#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class GreatWork_MODECollectionBuilder {
public:
    // XP2 declaration 0x21fe040
    static GameCore::Definition::GreatWork_MODE * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
