#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BarbarianAttackForce; }

namespace GameCore::Definition {

class BarbarianAttackForceCollectionBuilder {
public:
    // XP2 declaration 0x21e96a0
    static GameCore::Definition::BarbarianAttackForce * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e9950
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e9960
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
