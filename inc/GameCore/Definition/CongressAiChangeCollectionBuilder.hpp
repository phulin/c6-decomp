#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CongressAiChange; }

namespace GameCore::Definition {

class CongressAiChangeCollectionBuilder {
public:
    // XP2 declaration 0x21f0d10
    static GameCore::Definition::CongressAiChange * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f0e90
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f0ea0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
