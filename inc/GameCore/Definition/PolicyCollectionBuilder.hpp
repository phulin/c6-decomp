#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Policy; }

namespace GameCore::Definition {

class PolicyCollectionBuilder {
public:
    // XP2 declaration 0x22054c0
    static GameCore::Definition::Policy * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22056d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22056e0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
