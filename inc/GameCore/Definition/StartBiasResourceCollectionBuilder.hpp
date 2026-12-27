#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class StartBiasResource; }

namespace GameCore::Definition {

class StartBiasResourceCollectionBuilder {
public:
    // XP2 declaration 0x2217da0
    static GameCore::Definition::StartBiasResource * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217e60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217e70
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
