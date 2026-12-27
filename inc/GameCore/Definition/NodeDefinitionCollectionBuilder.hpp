#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NodeDefinition; }

namespace GameCore::Definition {

class NodeDefinitionCollectionBuilder {
public:
    // XP2 declaration 0x22047d0
    static GameCore::Definition::NodeDefinition * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22048b0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22048c0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
