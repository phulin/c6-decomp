#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Adjacent_AppealYieldChange; }

namespace GameCore::Definition {

class Adjacent_AppealYieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21e7df0
    static GameCore::Definition::Adjacent_AppealYieldChange * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e7f50
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e7f60
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
