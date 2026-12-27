#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Government; }

namespace GameCore::Definition {

class GovernmentCollectionBuilder {
public:
    // XP2 declaration 0x21fab80
    static GameCore::Definition::Government * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fadf0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fae00
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
