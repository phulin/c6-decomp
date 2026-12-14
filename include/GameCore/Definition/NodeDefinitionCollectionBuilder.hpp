#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class NodeDefinitionCollectionBuilder {
public:
    // XP2 declaration 0x22047d0
    static GameCore::Definition::NodeDefinition * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
