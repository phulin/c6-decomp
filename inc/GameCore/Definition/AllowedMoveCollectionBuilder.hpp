#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class AllowedMove; }

namespace GameCore::Definition {

class AllowedMoveCollectionBuilder {
public:
    // XP2 declaration 0x21e91d0
    static GameCore::Definition::AllowedMove * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e92b0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e92c0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
