#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GovernorCannotAssign; }

namespace GameCore::Definition {

class GovernorCannotAssignCollectionBuilder {
public:
    // XP2 declaration 0x21fb780
    static GameCore::Definition::GovernorCannotAssign * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fb820
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fb830
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
