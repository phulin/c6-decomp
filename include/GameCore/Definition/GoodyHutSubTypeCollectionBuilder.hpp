#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class GoodyHutSubTypeCollectionBuilder {
public:
    // XP2 declaration 0x21fa340
    static GameCore::Definition::GoodyHutSubType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
