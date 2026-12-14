#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Feature_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21f96d0
    static GameCore::Definition::Feature_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
