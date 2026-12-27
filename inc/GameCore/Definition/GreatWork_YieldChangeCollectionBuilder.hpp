#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GreatWork_YieldChange; }

namespace GameCore::Definition {

class GreatWork_YieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21fe2c0
    static GameCore::Definition::GreatWork_YieldChange * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fe380
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fe390
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
