#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement_BonusYieldChange; }

namespace GameCore::Definition {

class Improvement_BonusYieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21ffe70
    static GameCore::Definition::Improvement_BonusYieldChange * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fffd0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fffe0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
