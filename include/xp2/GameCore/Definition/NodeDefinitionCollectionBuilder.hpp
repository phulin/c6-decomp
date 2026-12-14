#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class NodeDefinitionCollectionBuilder {
public:
    // XP2 declaration 0x22047d0
    static GameCore::Definition::NodeDefinition * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22048b0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22048c0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
