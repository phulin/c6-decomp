#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Victory; }

namespace GameCore::Definition {

class VictoryCollectionBuilder {
public:
    // XP2 declaration 0x221ed70
    static GameCore::Definition::Victory * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221ef90
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221efa0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
